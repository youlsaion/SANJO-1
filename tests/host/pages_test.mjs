// SPDX-License-Identifier: MPL-2.0
import fs from "node:fs";
import assert from "node:assert/strict";
const stub = new Proxy({}, {get: () => () => 0});
const {instance} = await WebAssembly.instantiate(fs.readFileSync(process.argv[2]),
  {env:stub, wasi_snapshot_preview1:stub});
const e = instance.exports;
e._initialize();
e.web_master(1800);
e.web_boot();
const run = n => { while(n--) e.web_render(128); };
const read = e.sanjo_read;
run(80);
assert.equal(read(7),1,'Tour starts on boot');
// Exclude the nameplate, controls and instrument flashes from landscape checks.
const art = () => new Uint16Array(e.memory.buffer,e.web_fb(),240*140).slice(240*40);
for(let i=0;i<9;i++){
  const old = art();
  e.sanjo_control(6,i);
  run(220);
  const middle = art();
  run(280);
  const next = art();
  if(i){
    // A hard cut has no intermediate pixels common to neither endpoint.
    let changing=0;
    for(let p=0;p<next.length;p++)
      if(middle[p]!==old[p] && middle[p]!==next[p]) changing++;
    assert(changing>6000, 'missing dissolve on piece '+i);
  }
  assert.equal(read(6),i);
  let peak = 0;
  for(let j=0;j<2400;j++){
    run(1);
    for(const ptr of [e.web_out_l(),e.web_out_r()]){
      for(const x of new Float32Array(e.memory.buffer,ptr,128)) peak=Math.max(peak,Math.abs(x));
    }
  }
  assert.notDeepEqual(art(),next,'static scene '+i);
  console.log(i,peak);
  assert(peak>0.0001 && peak<1);
}
for(let i=0;i<6;i++){
  e.sanjo_control(i,30+i);
  run(25);
  assert.equal(read(i),30+i);
}
e.sanjo_control(6,9);
assert.equal(read(6),8);
function chord(bit){
  e.web_buttons(2 | (1<<bit)); run(35);
  e.web_buttons(0); run(90);
}
const before=read(8);
chord(4);
assert.notEqual(read(8),before);
chord(10);
assert.equal(read(7),0);
chord(10);
assert.equal(read(7),1);
console.log("Pages controls OK");
