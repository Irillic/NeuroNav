// protect-records: PreToolUse hook for Edit, Write, Bash and PowerShell.
// Rules and limits are described in docs/environment.md. Tests: node --test .claude/hooks/protect-records.test.mjs
// Uses Node built-in modules only. Any error exits with code 1, and the hook
// setting "onFailure": "block" then blocks the tool call.
import fs from 'node:fs';
import path from 'node:path';

const RECORD_FILE = /(?:^|\/)docs\/(?:research|requirements|adr|interfaces|plans)\/((RN|REQ|ADR|IF|MP)-\d+)[^/]*\.md$/i;
const RECORD_FOLDER = /docs[\\/]+(?:research|requirements|adr|interfaces|plans)(?![\w-])/i;
const FROZEN = { RN: ['accepted'], ADR: ['accepted', 'superseded'], REQ: ['withdrawn'] };
const REVISE_WITH_APPROVAL = { REQ: 'baselined', IF: 'agreed', MP: 'approved' };
const USER_ONLY = ['accepted', 'baselined', 'agreed', 'approved'];
const STATE_LINE = /^\|\s*State\s*\|\s*([^|\r\n]*?)\s*\|/im;

const stateOf = (text) => (text.match(STATE_LINE)?.[1] ?? '').trim();
const kindOf = (state) => state.split(/[\s,]+/)[0].toLowerCase();

function textAfter(tool, input, current) {
  if (tool === 'Write') {
    if (typeof input.content !== 'string') throw new Error('Write input without content');
    return input.content;
  }
  if (current === null) return null;
  const { old_string: oldText, new_string: newText } = input;
  if (typeof oldText !== 'string' || typeof newText !== 'string') throw new Error('Edit input without old_string or new_string');
  if (input.replace_all) return current.split(oldText).join(newText);
  const at = current.indexOf(oldText);
  return at < 0 ? null : current.slice(0, at) + newText + current.slice(at + oldText.length);
}

function onlyStateLineChanged(before, after) {
  const a = before.split(/\r?\n/); const b = after.split(/\r?\n/);
  if (a.length !== b.length) return false;
  const changed = a.map((line, i) => line !== b[i] ? i : -1).filter((i) => i >= 0);
  return changed.length === 1 && STATE_LINE.test(a[changed[0]]) && STATE_LINE.test(b[changed[0]]);
}

function decideFileEdit(tool, input, cwd) {
  const filePath = input.file_path;
  if (typeof filePath !== 'string' || filePath === '') throw new Error(`${tool} input without file_path`);
  const match = filePath.replace(/\\/g, '/').match(RECORD_FILE);
  if (!match) return null;
  const id = match[1].toUpperCase(); const type = match[2].toUpperCase();
  const absolute = path.resolve(cwd, filePath);
  const current = fs.existsSync(absolute) ? fs.readFileSync(absolute, 'utf8') : null;
  const next = textAfter(tool, input, current);
  const state = current === null ? '' : stateOf(current); const kind = kindOf(state);
  const nextState = next === null ? '' : stateOf(next); const nextKind = kindOf(nextState);

  if ((FROZEN[type] ?? []).includes(kind)) {
    if (type === 'ADR' && kind === 'accepted' && next && /^Superseded by ADR-\d{4}$/i.test(nextState) && onlyStateLineChanged(current, next)) {
      return ['ask', `protect-records: this changes only the State of ${id}, to "${nextState}". Approve only if you have accepted the ADR that replaces it.`];
    }
    return ['deny', `protect-records: ${id} is "${state}". Records in this state are not edited. Write a new record that supersedes or extends it, or ask the user to edit this file by hand.`];
  }
  if (REVISE_WITH_APPROVAL[type] === kind) {
    return ['ask', `protect-records: ${id} is "${state}". Changing it needs your approval. Check that Claude has shown you what the change affects.`];
  }
  if (USER_ONLY.includes(nextKind) && nextKind !== kind) {
    return ['ask', `protect-records: this sets ${id} to "${nextState}". Only you move a record to that state. Approve only if you asked for it.`];
  }
  return null;
}

function decide(event) {
  const tool = event.tool_name; const input = event.tool_input;
  if (!input || typeof input !== 'object') throw new Error('hook input without tool_input');
  if (tool === 'Edit' || tool === 'Write') return decideFileEdit(tool, input, event.cwd || process.cwd());
  if (tool === 'Bash' || tool === 'PowerShell') {
    if (typeof input.command !== 'string') throw new Error(`${tool} input without command`);
    if (RECORD_FOLDER.test(input.command)) {
      return ['ask', 'protect-records: this shell command names a records folder, and the hook cannot check what a shell command changes. Approve only if it does not change an accepted, baselined, agreed or approved record.'];
    }
  }
  return null;
}

try {
  const decision = decide(JSON.parse(fs.readFileSync(0, 'utf8')));
  if (decision) {
    process.stdout.write(JSON.stringify({
      hookSpecificOutput: { hookEventName: 'PreToolUse', permissionDecision: decision[0], permissionDecisionReason: decision[1] },
    }));
  }
} catch (error) {
  process.stderr.write(`protect-records hook failed: ${error.message}\n`);
  process.exit(1);
}
