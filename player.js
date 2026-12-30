// SPDX-License-Identifier: MPL-2.0
const $ = s => document.querySelector(s);
const choices = [...document.querySelectorAll(".piece")];
const sliders = [...document.querySelectorAll("input")];
const lcd = $("canvas").getContext("2d"), pixels = lcd.createImageData(240,240);
let context, ready, node;
function update({data:{screen,values}}){
  for(let i=0;i<screen.length;i++){
    const x=screen[i], c=(x>>>8)|(x<<8), p=i*4;
    pixels.data[p]=(c>>>8)&248;
    pixels.data[p+1]=(c>>>3)&252;
    pixels.data[p+2]=(c<<3)&248;
    pixels.data[p+3]=255;
  }
  lcd.putImageData(pixels,0,0);
  $("canvas").hidden=false;
  $("#still").hidden=true;
  choices.forEach((b,i)=>b.setAttribute("aria-pressed",i===values[6]));
  sliders.forEach((s,i)=>{
    if(!s.matches(":active")) s.value=values[i];
    s.nextElementSibling.value=values[i];
  });
  $("#tour").setAttribute("aria-pressed",!!values[7]);
  $("#status").textContent=choices[values[6]].textContent.trim()+" · TAKE "+values[8];
}
function fail(err){
  console.error(err);
  $("#status").textContent="브라우저 오디오 오류 · Reload in a modern browser over HTTPS or localhost.";
}
async function init(){
  const res=await fetch("emu/app.wasm");
  const module=await WebAssembly.compile(await res.arrayBuffer());
  await context.audioWorklet.addModule("processor.js");
  node=new AudioWorkletNode(context,"sanjo",{outputChannelCount:[2],processorOptions:{module}});
  node.onprocessorerror=fail;
  node.port.onmessage=update;
  node.connect(context.destination);
  $("fieldset").disabled=false;
}
async function play(i){
  try{
    context ??= new AudioContext({sampleRate:44100});
    await context.resume();
    await (ready ??= init());
    $("fieldset").disabled=false;
    if(i!=null) node.port.postMessage([6,i]);
    $("#play").textContent="Ⅱ  멈춤 · Pause";
  }catch(e){ fail(e); }
}
$("#play").onclick=async()=>{
  if(node && context.state==="running"){
    await context.suspend();
    $("fieldset").disabled=true;
    $("#play").textContent="▶  계속 · Resume";
  }else play(node ? null : 0);
};
choices.forEach((b,i)=>b.onclick=()=>play(i));
sliders.forEach((s,i)=>{
  s.oninput=()=>node.port.postMessage([i,+s.value]);
});
$("#new").onclick=()=>node.port.postMessage([4]);
$("#tour").onclick=()=>node.port.postMessage([10]);
