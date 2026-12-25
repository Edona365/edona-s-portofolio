const ring=document.querySelector('#archive-ring');
const stops=[...document.querySelectorAll('.archive-stop')];
const title=document.querySelector('#selected-title');
const count=document.querySelector('#selected-count');
const stage=document.querySelector('#ring-stage');
const scenes=stops.map((s)=>document.getElementById(s.dataset.scene));
let selected=0,rotation=0,pointerStart=null,dragStart=0,lastFrame=0,pauseUntil=0;
const reducedMotion=matchMedia('(prefers-reduced-motion: reduce)').matches;
function updateSelection(index){selected=(index+stops.length)%stops.length;stops.forEach((s,i)=>{s.classList.toggle('selected',i===selected);s.setAttribute('aria-pressed',String(i===selected))});title.textContent=stops[selected].querySelector('b').innerText.replace('\n',' ');count.textContent=String(selected+1).padStart(2,'0')+' / 06'}
function choose(index){selected=(index+stops.length)%stops.length;rotation=selected*60;updateSelection(selected);pauseUntil=performance.now()+1100}
function showScene(index){scenes.forEach((s,i)=>{s.classList.toggle('active',i===index);if(i===index)s.scrollTop=0});choose(index)}
stops.forEach((s,i)=>s.addEventListener('click',()=>choose(i)));
document.querySelector('#ring-prev').addEventListener('click',()=>choose(selected-1));
document.querySelector('#ring-next').addEventListener('click',()=>choose(selected+1));
document.querySelector('#ring-open').addEventListener('click',()=>showScene(selected));
document.querySelector('#run-portfolio').addEventListener('click',()=>showScene(1));
document.querySelectorAll('[data-home]').forEach((b)=>b.addEventListener('click',()=>showScene(0)));
document.querySelectorAll('a[href^=\"#\"]').forEach((a)=>a.addEventListener('click',(e)=>{const i=stops.findIndex((s)=>s.dataset.scene===a.hash.slice(1));if(i>=0){e.preventDefault();showScene(i)}}));
stage.addEventListener('pointerdown',(e)=>{pointerStart=e.clientX;dragStart=rotation;stage.setPointerCapture(e.pointerId)});
stage.addEventListener('pointermove',(e)=>{if(pointerStart===null)return;const delta=e.clientX-pointerStart;if(Math.abs(delta)>8)rotation=dragStart-delta*.42});
stage.addEventListener('pointerup',(e)=>{if(pointerStart===null)return;const delta=e.clientX-pointerStart;pointerStart=null;if(Math.abs(delta)>35){rotation=(rotation%360+360)%360;updateSelection(Math.round(rotation/60)%stops.length)}pauseUntil=performance.now()+1100});
stage.addEventListener('pointercancel',()=>{pointerStart=null;choose(selected)});
document.addEventListener('keydown',(e)=>{if(e.key==='ArrowRight')choose(selected+1);if(e.key==='ArrowLeft')choose(selected-1);if(e.key==='Enter'&&document.activeElement?.classList.contains('archive-stop'))showScene(selected)});
document.querySelectorAll('.reveal').forEach((e)=>e.classList.add('visible'));
showScene(0);
function spin(now){if(!lastFrame)lastFrame=now;const dt=Math.min(40,now-lastFrame);lastFrame=now;if(pointerStart===null&&!reducedMotion&&now>pauseUntil){rotation=(rotation+dt*.009)%360;const front=Math.round(rotation/60)%stops.length;if(front!==selected)updateSelection(front)}ring.style.transform=`rotateY(${-rotation}deg)`;requestAnimationFrame(spin)}requestAnimationFrame(spin);
