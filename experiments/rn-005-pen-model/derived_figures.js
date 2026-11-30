// Reproduces the derived figures D1-D7 of RN-005 from pen_model.js.
// Run from the repository root:  node experiments/rn-005-pen-model/derived_figures.js
// Needs only Node.js (18 or later). The Monte Carlo check uses random numbers,
// so its last digit can differ between runs; everything else is deterministic.
// All results are best-case model figures: Assumptions until measured (RN-005).
"use strict";
const M = require("./pen_model.js");

const f = (x, d = 2) => (x === undefined ? "-" : x.toFixed(d));
const HEADS = ["flatTag", "plate4", "cube", "frustum", "dots3d"];
const ORIGIN = [0, 0, 0, 0, 0, 0];

function pointsInCamera(S) {
  return S.faces.flatMap((fc) => fc.points).map((p) => M.transform(S, ORIGIN, p));
}

// ---- Check: Monte Carlo pose solve (Gauss-Newton) against the linearised estimate ----
function gaussian() {
  let u = 0, v = 0;
  while (u === 0) u = Math.random();
  while (v === 0) v = Math.random();
  return Math.sqrt(-2 * Math.log(u)) * Math.cos(2 * Math.PI * v);
}
function solve6(A, b) {
  const n = 6, W = A.map((r, i) => r.concat([b[i]]));
  for (let c = 0; c < n; c++) {
    let p = c;
    for (let r = c + 1; r < n; r++) if (Math.abs(W[r][c]) > Math.abs(W[p][c])) p = r;
    [W[c], W[p]] = [W[p], W[c]];
    for (let r = c + 1; r < n; r++) {
      const k = W[r][c] / W[c][c];
      for (let j = c; j <= n; j++) W[r][j] -= k * W[c][j];
    }
  }
  const x = Array(n).fill(0);
  for (let i = n - 1; i >= 0; i--) {
    let s = W[i][n];
    for (let j = i + 1; j < n; j++) s -= W[i][j] * x[j];
    x[i] = s / W[i][i];
  }
  return x;
}
function monteCarlo(opts, trials) {
  const S = M.setup(opts);
  const proj = (params) => S.used.flatMap((p) => M.projectPoint(S.fpx, S.cam, M.transform(S, params, p)));
  const truth = proj(ORIGIN);
  const tipTrue = M.transform(S, ORIGIN, S.tipBody);
  let se = 0, sl = 0, sd = 0;
  for (let t = 0; t < trials; t++) {
    const obs = truth.map((v) => v + S.opt.sigma * gaussian());
    let x = ORIGIN.slice();
    for (let it = 0; it < 8; it++) {
      const r0 = proj(x), res = obs.map((o, i) => o - r0[i]);
      const J = [];
      for (let k = 0; k < 6; k++) {
        const e = k < 3 ? 1e-6 : 1e-4, xp = x.slice(), xm = x.slice();
        xp[k] += e; xm[k] -= e;
        const a = proj(xp), b = proj(xm);
        J.push(a.map((v, i) => (v - b[i]) / (2 * e)));
      }
      const JTJ = J.map((ri) => J.map((rj) => ri.reduce((s, v, m) => s + v * rj[m], 0)));
      const JTr = J.map((ri) => ri.reduce((s, v, m) => s + v * res[m], 0));
      const d = solve6(JTJ, JTr);
      x = x.map((v, i) => v + d[i]);
    }
    const tip = M.transform(S, x, S.tipBody);
    const dx = tip[0] - tipTrue[0], dy = tip[1] - tipTrue[1], dz = tip[2] - tipTrue[2];
    se += dx * dx + dy * dy + dz * dz; sl += dx * dx + dy * dy; sd += dz * dz;
  }
  return { tip3d: Math.sqrt(se / trials), lateral: Math.sqrt(sl / trials), depth: Math.sqrt(sd / trials) };
}

console.log("Conditions unless stated: camera 600 mm from the tip, looking straight down, ideal pinhole lens; lever 120 mm;");
console.log("20 mm tags; 0.1 px noise per corner or dot; a face is used if seen within 70 deg of face-on; pen leans along the image's long side.\n");

console.log("CHECK  Linearised estimate vs Monte Carlo pose solve (2000 trials each)");
for (const o of [{ head: "flatTag", tilt: 30 }, { head: "frustum", tilt: 0 }, { head: "cube", tilt: 30 }, { head: "dots3d", tilt: 0 }]) {
  const lin = M.evaluate(o), mc = monteCarlo(o, 2000);
  console.log(`  ${o.head.padEnd(8)} lean ${String(o.tilt).padStart(2)}: linear ${f(lin.tip3d, 3)} mm | Monte Carlo ${f(mc.tip3d, 3)} mm (ratio ${f(mc.tip3d / lin.tip3d, 3)})`);
}

console.log("\nD1  Best-case 3D tip error, mm, 1 sigma, at 0 / 30 / 45 / 60 deg lean");
for (const cam of ["arducam12", "basler12", "arducam39"]) {
  console.log(`  ${M.CAMERAS[cam].label}`);
  for (const head of HEADS) {
    const vals = [0, 30, 45, 60].map((t) => { const r = M.evaluate({ camera: cam, head, tilt: t }); return r.error ? "none" : f(r.tip3d); });
    console.log(`    ${M.HEADS[head].padEnd(36)} ${vals.join(" / ")}`);
  }
}
console.log("  Worst case over lean 0-60 deg and turn 0-90 deg, Arducam + 12 mm:");
for (const head of HEADS) {
  let worst = 0, at = "", none = 0, n = 0;
  for (let tilt = 0; tilt <= 60; tilt += 5) for (let roll = 0; roll <= 90; roll += 15) {
    n++;
    const r = M.evaluate({ head, tilt, roll });
    if (r.error) { none++; continue; }
    if (r.tip3d > worst) { worst = r.tip3d; at = `lean ${tilt}, turn ${roll}`; }
  }
  console.log(`    ${M.HEADS[head].padEnd(36)} worst ${f(worst)} mm at ${at}; no pose in ${none} of ${n}`);
}

console.log("\nD2  Image change from 1 deg of head rotation (shape only, common shift removed), Arducam + 12 mm");
for (const [head, tilt] of [["flatTag", 0], ["flatTag", 30], ["frustum", 0], ["frustum", 30]]) {
  const S = M.setup({ head, tilt });
  const d = Math.PI / 180;
  let maxShift = 0;
  for (const w of [[d, 0, 0], [0, d, 0]]) {
    const a = S.used.map((p) => M.projectPoint(S.fpx, S.cam, M.transform(S, ORIGIN, p)));
    const b = S.used.map((p) => M.projectPoint(S.fpx, S.cam, M.transform(S, [...w, 0, 0, 0], p)));
    const mx = a.reduce((s, q, i) => s + (b[i][0] - q[0]), 0) / a.length;
    const my = a.reduce((s, q, i) => s + (b[i][1] - q[1]), 0) / a.length;
    for (let i = 0; i < a.length; i++) maxShift = Math.max(maxShift, Math.hypot(b[i][0] - a[i][0] - mx, b[i][1] - a[i][1] - my));
  }
  console.log(`  ${M.HEADS[head].padEnd(36)} lean ${String(tilt).padStart(2)}: ${f(maxShift, 3)} px; the tip 120 mm away moves ${f(120 * Math.sin(d))} mm`);
}

console.log("\nD3  Effect of the lever, truncated pyramid, lean 30 deg, Arducam + 12 mm");
for (const lever of [60, 90, 120, 150, 200]) {
  const r = M.evaluate({ head: "frustum", tilt: 30, lever });
  console.log(`  lever ${String(lever).padStart(3)} mm: 3D ${f(r.tip3d, 3)} (sideways ${f(r.tipLateral, 3)}, depth ${f(r.tipDepth, 3)}) mm; head centre ${f(r.headDistance, 0)} mm from the camera`);
}

console.log("\nD4  Where the head sits, truncated pyramid, lever 120 mm");
for (const tilt of [0, 15, 30, 45, 60]) {
  const r = M.evaluate({ head: "frustum", tilt });
  const zs = pointsInCamera(M.setup({ head: "frustum", tilt })).map((p) => p[2]);
  console.log(`  lean ${String(tilt).padStart(2)}: centre ${f(r.headDistance, 0)} mm from the camera, ${f(r.headLateral, 0)} mm sideways of the tip; whole head spans ${f(Math.min(...zs), 0)}-${f(Math.max(...zs), 0)} mm`);
}

console.log("\nD5  Sharp range around 500 mm, blur at most 2 px");
for (const cam of ["arducam12", "basler12"]) {
  const parts = [2, 2.8, 4].map((N) => { const s = M.sharpRange(cam, 500, N, 2); return `f/${N}: ${f(s.total, 0)} mm (${f(s.near, 0)}-${f(s.far, 0)})`; });
  console.log(`  ${M.CAMERAS[cam].label.padEnd(36)} ${parts.join("; ")}`);
}

console.log("\nD6  Share of the half-image used by the whole head (1.00 = at the edge), worst over tip positions in the 5 x 5 cm area");
for (const cam of ["arducam12", "basler12"]) for (const azim of [0, 90]) for (const aim of [0, 40]) {
  const row = [0, 15, 30, 45, 60].map((tilt) => {
    let worst = 0;
    for (const ex of [-25, 0, 25]) for (const ey of [-25, 0, 25]) {
      const ax = azim === 0 ? aim : 0, ay = azim === 90 ? aim : 0;
      const S = M.setup({ camera: cam, head: "frustum", tilt, azim, tipOffset: [ex - ax, ey - ay] });
      for (const X of pointsInCamera(S)) {
        const q = M.projectPoint(S.fpx, S.cam, X);
        worst = Math.max(worst, Math.abs(q[0] - S.cam.w / 2) / (S.cam.w / 2), Math.abs(q[1] - S.cam.h / 2) / (S.cam.h / 2));
      }
    }
    return `${tilt}: ${f(worst)}`;
  });
  console.log(`  ${cam}, leans along the ${azim === 0 ? "long " : "short"} side, aimed ${String(aim).padStart(2)} mm toward the head:  ${row.join("  ")}`);
}

console.log("\nD7  Pixel size on the head compared with the LARK pointer (RN-005 F8)");
{
  const r = M.evaluate({ head: "frustum", tilt: 30 });
  const lark = 0.00345 * 1000 / 6; // 3.45 um pixel, 6 mm lens, 1 m
  const ratio = r.mmPerPixelAtHead / lark;
  console.log(`  here ${f(r.mmPerPixelAtHead, 3)} mm per pixel; LARK about ${f(lark, 3)} mm; ratio ${f(ratio, 2)}`);
  console.log(`  LARK single-camera 1.49-2.86 mm scaled by that ratio: ${f(1.49 * ratio)}-${f(2.86 * ratio)} mm (rough; heads, distance, software and reference differ)`);
}
