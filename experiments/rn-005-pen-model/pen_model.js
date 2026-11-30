// First-order model of single-camera pen-tip error, for RN-005.
// Camera frame: origin at the camera centre, Z along the optical axis
// towards the work area, X along the long side of the image, Y along the
// short side. Units: mm for lengths, pixels for image noise, degrees for angles.
// The estimate is a linearised (Cramer-Rao style) bound: it assumes independent
// Gaussian noise of sigma pixels on every image point and an ideal pinhole
// camera. It does NOT model the planar-pose "flip" ambiguity, lens distortion,
// blur, printing error or calibration error, so real errors will be larger.

(function (root) {
  "use strict";

  const CAMERAS = {
    arducam12: { label: "Arducam B0576 + 12 mm lens", f: 12, pix: 0.0029, w: 1920, h: 1080 },
    basler12: { label: "Basler daA3840-45uc + 12 mm lens", f: 12, pix: 0.0020, w: 3840, h: 2160 },
    arducam39: { label: "Arducam B0576 + stock 3.9 mm lens", f: 3.9, pix: 0.0029, w: 1920, h: 1080 },
  };

  const HEADS = {
    flatTag: "One flat tag on top",
    plate4: "Flat plate, 4 tags",
    cube: "Cube, tags on 5 faces",
    frustum: "Truncated pyramid, tags on 5 faces",
    dots3d: "3D dot cluster (6 dots)",
  };

  const deg = Math.PI / 180;

  function add(a, b) { return [a[0] + b[0], a[1] + b[1], a[2] + b[2]]; }
  function sub(a, b) { return [a[0] - b[0], a[1] - b[1], a[2] - b[2]]; }
  function scale(a, s) { return [a[0] * s, a[1] * s, a[2] * s]; }
  function dot(a, b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
  function cross(a, b) {
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
  }
  function norm(a) { return Math.sqrt(dot(a, a)); }
  function unit(a) { return scale(a, 1 / norm(a)); }
  // R is stored as columns [e1, e2, e3]; R*p = p0*e1 + p1*e2 + p2*e3
  function rotApply(R, p) { return add(add(scale(R[0], p[0]), scale(R[1], p[1])), scale(R[2], p[2])); }

  // Rodrigues rotation of vector v by rotation vector w (radians)
  function rodrigues(w, v) {
    const th = norm(w);
    if (th < 1e-15) return v.slice();
    const k = scale(w, 1 / th);
    const c = Math.cos(th), s = Math.sin(th);
    return add(add(scale(v, c), scale(cross(k, v), s)), scale(k, dot(k, v) * (1 - c)));
  }

  // Pen orientation. tilt: from vertical (camera axis); azim: 0 = tilts along
  // the image long side, 90 = along the short side; roll: about the pen axis.
  function penFrame(tiltDeg, azimDeg, rollDeg) {
    const t = tiltDeg * deg, a = azimDeg * deg, r = rollDeg * deg;
    // e3: from tip towards the head, i.e. up towards the camera (negative Z)
    const e3 = [Math.sin(t) * Math.cos(a), Math.sin(t) * Math.sin(a), -Math.cos(t)];
    // reference perpendicular: in the tilt plane
    let ref = [Math.cos(t) * Math.cos(a), Math.cos(t) * Math.sin(a), Math.sin(t)];
    ref = unit(ref);
    const ref2 = cross(e3, ref);
    const e1 = add(scale(ref, Math.cos(r)), scale(ref2, Math.sin(r)));
    const e2 = cross(e3, e1);
    return [e1, e2, e3];
  }

  function squareCorners(cx, cy, cz, s, uAxis, vAxis) {
    // corners of a square of side s centred at (cx,cy,cz) in the plane spanned by uAxis, vAxis
    const c = [cx, cy, cz], h = s / 2, out = [];
    for (const [a, b] of [[-h, -h], [h, -h], [h, h], [-h, h]]) {
      out.push(add(c, add(scale(uAxis, a), scale(vAxis, b))));
    }
    return out;
  }

  // Body-frame points of each head, origin at the head centre, z along the pen axis.
  // Each face: { normal (body), points (body) }
  function headFaces(type, opt) {
    const X = [1, 0, 0], Y = [0, 1, 0], Z = [0, 0, 1];
    const tag = opt.tag;
    if (type === "flatTag") {
      return [{ normal: Z, points: squareCorners(0, 0, 0, tag, X, Y), kind: "tag" }];
    }
    if (type === "plate4") {
      const g = opt.plateSpacing, pts = [];
      for (const [i, j] of [[-1, -1], [1, -1], [1, 1], [-1, 1]]) {
        pts.push(...squareCorners(i * g / 2, j * g / 2, 0, tag, X, Y));
      }
      return [{ normal: Z, points: pts, kind: "tag" }];
    }
    if (type === "cube") {
      const c = opt.cube / 2;
      return [
        { normal: Z, points: squareCorners(0, 0, c, tag, X, Y), kind: "tag" },
        { normal: X, points: squareCorners(c, 0, 0, tag, Y, Z), kind: "tag" },
        { normal: scale(X, -1), points: squareCorners(-c, 0, 0, tag, Y, Z), kind: "tag" },
        { normal: Y, points: squareCorners(0, c, 0, tag, X, Z), kind: "tag" },
        { normal: scale(Y, -1), points: squareCorners(0, -c, 0, tag, X, Z), kind: "tag" },
      ];
    }
    if (type === "frustum") {
      // top face perpendicular to the pen axis, four side faces sloping down and out.
      // Side-face normals make angle `slope` with the pen axis.
      // The origin is at mid-height, so "lever" means tip to head centre as for the other heads.
      const a = opt.frustumTop, L = opt.frustumSlant, al = opt.frustumSlope * deg;
      const zTop = (L * Math.sin(al)) / 2;
      const faces = [{ normal: Z, points: squareCorners(0, 0, zTop, tag, X, Y), kind: "tag" }];
      for (let k = 0; k < 4; k++) {
        const b = k * Math.PI / 2;
        const radial = [Math.cos(b), Math.sin(b), 0];
        const n = [Math.sin(al) * Math.cos(b), Math.sin(al) * Math.sin(b), Math.cos(al)];
        const v = [Math.cos(al) * Math.cos(b), Math.cos(al) * Math.sin(b), -Math.sin(al)]; // down the slope
        const u = [-Math.sin(b), Math.cos(b), 0];
        const centre = add(add(scale(radial, a / 2), [0, 0, zTop]), scale(v, L / 2));
        faces.push({ normal: n, points: squareCorners(centre[0], centre[1], centre[2], tag, u, v), kind: "tag" });
      }
      return faces;
    }
    if (type === "dots3d") {
      const r = opt.dotSpread / 2;
      // non-planar, asymmetric so the layout is unique
      const pts = [[r, 0, 0], [-r, 0, 0.3 * r], [0, r, 0.6 * r], [0, -0.7 * r, 0.1 * r], [0.5 * r, 0.5 * r, 1.2 * r], [-0.4 * r, -0.3 * r, 0.9 * r]];
      // dots are treated as visible from any direction in the upper hemisphere
      return pts.map((p) => ({ normal: null, points: [p], kind: "dot" }));
    }
    throw new Error("unknown head type: " + type);
  }

  const DEFAULTS = {
    camera: "arducam12",
    distance: 600, // camera centre to tip, mm
    tipOffset: [0, 0], // tip position in the work area, mm, relative to the optical axis
    tilt: 30, azim: 0, roll: 0,
    lever: 120, // tip to head centre along the pen axis, mm
    head: "cube",
    tag: 20, plateSpacing: 24, cube: 26, dotSpread: 50,
    frustumTop: 26, frustumSlant: 26, frustumSlope: 45,
    sigma: 0.1, // image point noise, pixels (1 sigma, per axis)
    maxView: 70, // a face is used if viewed within this angle of its normal, degrees
  };

  function setup(o) {
    const opt = Object.assign({}, DEFAULTS, o || {});
    const cam = CAMERAS[opt.camera];
    if (!cam) throw new Error("unknown camera: " + opt.camera);
    const fpx = cam.f / cam.pix;
    const R0 = penFrame(opt.tilt, opt.azim, opt.roll);
    const tip = [opt.tipOffset[0], opt.tipOffset[1], opt.distance];
    const C = add(tip, scale(R0[2], opt.lever));
    const tipBody = [0, 0, -opt.lever];
    const faces = headFaces(opt.head, opt);
    const used = [];
    const faceInfo = [];
    for (const f of faces) {
      if (f.normal === null) {
        for (const p of f.points) used.push(p);
        continue;
      }
      const nC = rotApply(R0, f.normal);
      const centreBody = f.points.reduce((s, p) => add(s, p), [0, 0, 0]).map((v) => v / f.points.length);
      const centreC = add(C, rotApply(R0, centreBody));
      const toCam = unit(scale(centreC, -1));
      const cosv = dot(nC, toCam);
      const ang = Math.acos(Math.max(-1, Math.min(1, cosv))) / deg;
      const visible = ang < opt.maxView;
      faceInfo.push({ angle: ang, visible });
      if (visible) for (const p of f.points) used.push(p);
    }
    return { opt, cam, fpx, R0, tip, C, tipBody, used, faceInfo, faces };
  }

  function projectPoint(fpx, cam, X) {
    return [fpx * X[0] / X[2] + cam.w / 2, fpx * X[1] / X[2] + cam.h / 2];
  }

  // param vector: [wx, wy, wz, tx, ty, tz]; rotation about the head centre
  function transform(S, params, pBody) {
    const w = params.slice(0, 3), t = params.slice(3, 6);
    return add(add(S.C, t), rodrigues(w, rotApply(S.R0, pBody)));
  }

  function invert(M) {
    const n = M.length;
    const A = M.map((row, i) => row.concat(Array.from({ length: n }, (_, j) => (i === j ? 1 : 0))));
    for (let c = 0; c < n; c++) {
      let piv = c;
      for (let r = c + 1; r < n; r++) if (Math.abs(A[r][c]) > Math.abs(A[piv][c])) piv = r;
      if (Math.abs(A[piv][c]) < 1e-300) throw new Error("singular information matrix");
      [A[c], A[piv]] = [A[piv], A[c]];
      const d = A[c][c];
      for (let j = 0; j < 2 * n; j++) A[c][j] /= d;
      for (let r = 0; r < n; r++) {
        if (r === c) continue;
        const f = A[r][c];
        if (f !== 0) for (let j = 0; j < 2 * n; j++) A[r][j] -= f * A[c][j];
      }
    }
    return A.map((row) => row.slice(n));
  }

  function evaluate(o) {
    const S = setup(o);
    const { opt, cam, fpx } = S;
    const result = {
      camera: cam.label,
      pointsUsed: S.used.length,
      facesVisible: S.faceInfo.filter((f) => f.visible).length,
      faceAngles: S.faceInfo.map((f) => f.angle),
      headDistance: S.C[2],
      headLateral: Math.hypot(S.C[0] - S.tip[0], S.C[1] - S.tip[1]),
      mmPerPixelAtHead: S.C[2] / fpx,
    };
    // image positions
    result.imagePoints = S.used.map((p) => projectPoint(fpx, cam, transform(S, [0, 0, 0, 0, 0, 0], p)));
    result.tipImage = projectPoint(fpx, cam, S.tip);
    result.allInImage = result.imagePoints.every((q) => q[0] >= 0 && q[0] <= cam.w && q[1] >= 0 && q[1] <= cam.h);
    if (S.used.length < 4) {
      result.error = "fewer than 4 image points: pose cannot be computed";
      return result;
    }
    // Jacobian of image points wrt params (central differences)
    const eps = [1e-6, 1e-6, 1e-6, 1e-4, 1e-4, 1e-4];
    const rows = [];
    for (const p of S.used) { rows.push([]); rows.push([]); }
    for (let k = 0; k < 6; k++) {
      const pp = [0, 0, 0, 0, 0, 0], pm = [0, 0, 0, 0, 0, 0];
      pp[k] = eps[k]; pm[k] = -eps[k];
      S.used.forEach((p, i) => {
        const a = projectPoint(fpx, cam, transform(S, pp, p));
        const b = projectPoint(fpx, cam, transform(S, pm, p));
        rows[2 * i][k] = (a[0] - b[0]) / (2 * eps[k]);
        rows[2 * i + 1][k] = (a[1] - b[1]) / (2 * eps[k]);
      });
    }
    const F = Array.from({ length: 6 }, () => Array(6).fill(0));
    for (const r of rows) for (let i = 0; i < 6; i++) for (let j = 0; j < 6; j++) F[i][j] += r[i] * r[j];
    const s2 = opt.sigma * opt.sigma;
    let cov;
    try {
      cov = invert(F).map((row) => row.map((v) => v * s2));
    } catch (e) {
      result.error = e.message;
      return result;
    }
    // tip Jacobian (3x6)
    const Jt = [[], [], []];
    for (let k = 0; k < 6; k++) {
      const pp = [0, 0, 0, 0, 0, 0], pm = [0, 0, 0, 0, 0, 0];
      pp[k] = eps[k]; pm[k] = -eps[k];
      const a = transform(S, pp, S.tipBody), b = transform(S, pm, S.tipBody);
      for (let i = 0; i < 3; i++) Jt[i][k] = (a[i] - b[i]) / (2 * eps[k]);
    }
    const tipCov = [0, 1, 2].map((i) => [0, 1, 2].map((j) => {
      let s = 0;
      for (let a = 0; a < 6; a++) for (let b = 0; b < 6; b++) s += Jt[i][a] * cov[a][b] * Jt[j][b];
      return s;
    }));
    result.tipLateral = Math.sqrt(tipCov[0][0] + tipCov[1][1]);
    result.tipDepth = Math.sqrt(tipCov[2][2]);
    result.tip3d = Math.sqrt(tipCov[0][0] + tipCov[1][1] + tipCov[2][2]);
    // rotation uncertainty (degrees, RMS over the three axes)
    result.rotRms = Math.sqrt(cov[0][0] + cov[1][1] + cov[2][2]) / deg;
    // head-centre position uncertainty
    result.headPos3d = Math.sqrt(cov[3][3] + cov[4][4] + cov[5][5]);
    return result;
  }

  // Depth of field (total sharp range) for a thin lens at distance s, blur <= blurPx pixels
  function sharpRange(cameraKey, s, fNumber, blurPx) {
    const cam = CAMERAS[cameraKey];
    const c = blurPx * cam.pix, f = cam.f, N = fNumber;
    const H = (f * f) / (N * c) + f;
    const near = (s * (H - f)) / (H + s - 2 * f);
    const far = s < H ? (s * (H - f)) / (H - s) : Infinity;
    return { near, far, total: far - near };
  }

  function fieldAt(cameraKey, z) {
    const cam = CAMERAS[cameraKey];
    return { w: (cam.w * cam.pix * z) / cam.f, h: (cam.h * cam.pix * z) / cam.f };
  }

  const api = { CAMERAS, HEADS, DEFAULTS, evaluate, sharpRange, fieldAt, penFrame, setup, projectPoint, transform, headFaces, rotApply, add, scale };
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.PenModel = api;
})(this);
