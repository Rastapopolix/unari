// SPDX-License-Identifier: GPL-3.0-only
// The built package, read as the install page will read it: the checksums, Unari's identity and the update loader. On GitHub its size and SHA-256 are said beside the run. node tests/package_test.mjs file.fwsc
import { readFileSync } from "node:fs";
import { Package, productOf, logicalImage, sha256hex } from "./pkg/fm1pkg.js";
const raw = new Uint8Array(readFileSync(process.argv[2])), want = process.argv[3] || "FM-1_627", bad = [];
let p; try { p = new Package(raw); } catch (e) { bad.push("not a sound package: " + e.message); }
const id = productOf(raw); if (id !== want) bad.push(`the identity is ${JSON.stringify(id)}, not ${want}`);
const has = (b, s) => Buffer.from(b).includes(Buffer.from(s, "latin1"));
if (!has(raw, "FELUCCA-LOADER-1")) bad.push("no update loader in it");
const words = `${raw.length} bytes, ${id}, SHA-256 ${await sha256hex(raw)}, image ${logicalImage(raw).length}`;
for (const b of bad) console.log(process.env.GITHUB_ACTIONS ? "::error::" + b : "FAIL " + b);
if (!bad.length) console.log((process.env.GITHUB_ACTIONS ? "::notice title=The package is sound::" : "package_test: ") + words);
process.exit(bad.length ? 1 : 0);
