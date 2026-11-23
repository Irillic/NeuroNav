// Tests for protect-records.mjs. Run: node --test .claude/hooks/protect-records.test.mjs
// Each case runs the hook as Claude Code does: JSON on stdin, decision on stdout.
import { test, before, after } from 'node:test';
import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const HOOK = fileURLToPath(new URL('./protect-records.mjs', import.meta.url));
let root;

const record = (id, state) => `# ${id}: Title\n\n| Field | Value |\n|---|---|\n| State | ${state} |\n| Date | 2026-11-23 |\n\n## Decision\n\nProposed: Option 1.\n`;
const file = (rel) => path.join(root, ...rel.split('/'));
const put = (rel, text) => { fs.mkdirSync(path.dirname(file(rel)), { recursive: true }); fs.writeFileSync(file(rel), text); };

function run(toolName, toolInput, rawInput) {
  const input = rawInput ?? JSON.stringify({ hook_event_name: 'PreToolUse', cwd: root, tool_name: toolName, tool_input: toolInput });
  const r = spawnSync(process.execPath, [HOOK], { input, encoding: 'utf8' });
  const out = r.stdout ? JSON.parse(r.stdout).hookSpecificOutput : undefined;
  return { code: r.status, decision: out?.permissionDecision ?? 'none', reason: out?.permissionDecisionReason ?? '', stderr: r.stderr };
}
const edit = (rel, oldText, newText, extra = {}) => run('Edit', { file_path: file(rel), old_string: oldText, new_string: newText, ...extra });
const write = (rel, content) => run('Write', { file_path: file(rel), content });

before(() => {
  root = fs.mkdtempSync(path.join(os.tmpdir(), 'protect-records-'));
  put('docs/adr/ADR-0004-accepted.md', record('ADR-0004', 'Accepted'));
  put('docs/adr/ADR-0005-proposed.md', record('ADR-0005', 'Proposed'));
  put('docs/adr/ADR-0006-superseded.md', record('ADR-0006', 'Superseded by ADR-0004'));
  put('docs/requirements/REQ-001-baselined.md', record('REQ-001', 'Baselined'));
  put('docs/requirements/REQ-002-draft.md', record('REQ-002', 'Draft'));
  put('docs/requirements/REQ-003-withdrawn.md', record('REQ-003', 'Withdrawn'));
  put('docs/research/RN-001-accepted.md', record('RN-001', 'Accepted by the user, 2026-11-23'));
  put('docs/research/RN-002-draft.md', record('RN-002', 'Draft'));
  put('docs/interfaces/IF-001-agreed.md', record('IF-001', 'Agreed'));
  put('docs/plans/MP-001-approved.md', record('MP-001', 'Approved'));
  put('docs/STATUS.md', '# Status\n\n| State | Accepted |\n');
  put('notes/ADR-0004-copy.md', record('ADR-0004', 'Accepted'));
});
after(() => fs.rmSync(root, { recursive: true, force: true }));

test('denies a body change to an accepted ADR', () => {
  const r = edit('docs/adr/ADR-0004-accepted.md', 'Option 1', 'Option 2');
  assert.equal(r.decision, 'deny'); assert.match(r.reason, /ADR-0004 is "Accepted"/);
});
test('asks when only the State of an accepted ADR changes to Superseded by ADR-NNNN', () => {
  assert.equal(edit('docs/adr/ADR-0004-accepted.md', '| State | Accepted |', '| State | Superseded by ADR-0007 |').decision, 'ask');
});
test('denies Superseded without an ADR number', () => {
  assert.equal(edit('docs/adr/ADR-0004-accepted.md', '| State | Accepted |', '| State | Superseded |').decision, 'deny');
});
test('denies a State change to Superseded that also changes other text', () => {
  const now = fs.readFileSync(file('docs/adr/ADR-0004-accepted.md'), 'utf8');
  const next = now.replace('| State | Accepted |', '| State | Superseded by ADR-0007 |').replace('Option 1', 'Option 2');
  assert.equal(write('docs/adr/ADR-0004-accepted.md', next).decision, 'deny');
});
test('denies overwriting an accepted ADR', () => {
  assert.equal(write('docs/adr/ADR-0004-accepted.md', '# replaced\n').decision, 'deny');
});
test('denies an edit to an accepted ADR even when the old text is not found', () => {
  assert.equal(edit('docs/adr/ADR-0004-accepted.md', 'text that is not there', 'x').decision, 'deny');
});
test('denies any change to a superseded ADR', () => {
  assert.equal(edit('docs/adr/ADR-0006-superseded.md', 'Option 1', 'Option 2').decision, 'deny');
});
test('allows normal permissions for a body change to a proposed ADR', () => {
  assert.equal(edit('docs/adr/ADR-0005-proposed.md', 'Option 1', 'Option 2').decision, 'none');
});
test('asks when an edit sets a proposed ADR to Accepted', () => {
  const r = edit('docs/adr/ADR-0005-proposed.md', '| State | Proposed |', '| State | Accepted |');
  assert.equal(r.decision, 'ask'); assert.match(r.reason, /sets ADR-0005 to "Accepted"/);
});
test('asks when replace_all sets Accepted', () => {
  assert.equal(edit('docs/adr/ADR-0005-proposed.md', 'Proposed', 'Accepted', { replace_all: true }).decision, 'ask');
});
test('asks when a new record is written directly as Accepted', () => {
  assert.equal(write('docs/adr/ADR-0009-new.md', record('ADR-0009', 'Accepted')).decision, 'ask');
});
test('allows normal permissions for a new record written as Proposed', () => {
  assert.equal(write('docs/adr/ADR-0010-new.md', record('ADR-0010', 'Proposed')).decision, 'none');
});
test('asks for any change to a baselined requirement', () => {
  assert.equal(edit('docs/requirements/REQ-001-baselined.md', 'Option 1', 'Option 2').decision, 'ask');
});
test('allows normal permissions for a draft requirement', () => {
  assert.equal(edit('docs/requirements/REQ-002-draft.md', 'Option 1', 'Option 2').decision, 'none');
});
test('asks when a draft requirement is set to Baselined', () => {
  assert.equal(edit('docs/requirements/REQ-002-draft.md', '| State | Draft |', '| State | Baselined |').decision, 'ask');
});
test('denies any change to a withdrawn requirement', () => {
  assert.equal(edit('docs/requirements/REQ-003-withdrawn.md', 'Option 1', 'Option 2').decision, 'deny');
});
test('denies a change to an accepted research note with a dated state', () => {
  assert.equal(edit('docs/research/RN-001-accepted.md', 'Option 1', 'Option 2').decision, 'deny');
});
test('asks when a draft research note is set to Accepted', () => {
  assert.equal(edit('docs/research/RN-002-draft.md', '| State | Draft |', '| State | Accepted by the user, 2026-11-24 |').decision, 'ask');
});
test('asks for changes to an agreed interface and an approved module plan', () => {
  assert.equal(edit('docs/interfaces/IF-001-agreed.md', 'Option 1', 'Option 2').decision, 'ask');
  assert.equal(edit('docs/plans/MP-001-approved.md', 'Option 1', 'Option 2').decision, 'ask');
});
test('ignores files that are not records', () => {
  assert.equal(edit('docs/STATUS.md', 'Accepted', 'Draft').decision, 'none');
  assert.equal(edit('notes/ADR-0004-copy.md', 'Option 1', 'Option 2').decision, 'none');
});
test('handles replacement patterns in new text literally', () => {
  assert.equal(edit('docs/adr/ADR-0005-proposed.md', 'Option 1', '$& and $1').decision, 'none');
});
test('recognises Windows separators', { skip: process.platform !== 'win32' }, () => {
  const r = run('Edit', { file_path: file('docs/adr/ADR-0004-accepted.md').replace(/\//g, '\\'), old_string: 'Option 1', new_string: 'x' });
  assert.equal(r.decision, 'deny');
});
test('asks for shell commands that name a records folder, in either shell', () => {
  assert.equal(run('Bash', { command: "sed -i 's/1/2/' docs/adr/ADR-0004-accepted.md" }).decision, 'ask');
  assert.equal(run('PowerShell', { command: 'Set-Content docs\\requirements\\REQ-001.md x' }).decision, 'ask');
  assert.equal(run('Bash', { command: 'git status --short' }).decision, 'none');
  assert.equal(run('Bash', { command: 'ls docs/adrs-old' }).decision, 'none');
});
test('fails with exit code 1 on malformed input, so onFailure can block', () => {
  for (const r of [run(null, null, 'not json'), run('Edit', { old_string: 'a', new_string: 'b' }), run('Write', { file_path: file('docs/adr/ADR-0011.md') }), run('Bash', {})]) {
    assert.equal(r.code, 1); assert.equal(r.decision, 'none'); assert.match(r.stderr, /protect-records hook failed/);
  }
});
test('records are left unchanged by the hook itself', () => {
  assert.equal(fs.readFileSync(file('docs/adr/ADR-0004-accepted.md'), 'utf8'), record('ADR-0004', 'Accepted'));
});
