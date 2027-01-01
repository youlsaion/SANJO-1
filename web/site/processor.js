// SPDX-License-Identifier: MPL-2.0
class Sanjo extends AudioWorkletProcessor {
  constructor({processorOptions:{module}}) {
    super();
    const stub = new Proxy({}, {get:()=>()=>0});
    // Give plat_ticks24 a different time origin on each visit.
    const origin = Math.random() * 120;
    const wasi = new Proxy({clock_time_get: (_id, _precision, ptr) => {
      const ns = Math.floor((origin + currentTime) * 1e9);
      const view = new DataView(this.e.memory.buffer);
      view.setUint32(ptr, ns, true);
      view.setUint32(ptr + 4, Math.floor(ns / 4294967296), true);
      return 0;
    }}, {get:(obj,key)=>obj[key] ?? (()=>0)});
    const e = this.e = new WebAssembly.Instance(module, {env:stub,wasi_snapshot_preview1:wasi}).exports;
    e._initialize();
    e.web_master(1800);
    e.web_boot();
    this.commands = [];
    this.timer = this.frame = 0;
    this.port.onmessage = ({data}) => this.commands.push(data);
  }
  process(_, [channels]) {
    const e = this.e, n = channels[0].length;
    if(this.timer <= 0 && this.commands.length){
      const [key,val] = this.commands.shift();
      if(val !== undefined) e.sanjo_control(key,val);
      else {
        e.web_buttons(2 | (1 << key));
        this.timer = 8192;
      }
    }
    if(this.timer > 0){
      this.timer -= n;
      if(this.timer <= 4096) e.web_buttons(0);
    }
    e.web_render(n);
    channels[0].set(new Float32Array(e.memory.buffer,e.web_out_l(),n));
    channels[1].set(new Float32Array(e.memory.buffer,e.web_out_r(),n));
    if((this.frame++ % 36) === 0){
      const screen = new Uint16Array(e.memory.buffer,e.web_fb(),57600).slice();
      this.port.postMessage({screen,values:Array.from({length:9},(_,i)=>e.sanjo_read(i))},[screen.buffer]);
    }
    return true;
  }
}
registerProcessor("sanjo",Sanjo);
