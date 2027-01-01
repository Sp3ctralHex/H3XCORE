'use strict';
const $=id=>document.getElementById(id);
const grid=$('screen-grid'),detail=$('detail'),back=$('back');
const menu=[['Locksmith','▣'],['Key Workshop','⌁'],['Safe Care','◉'],['Display','▤'],['Device Info','◇'],['Settings','⚙']];
const steps=[['Confirm service consent','Record model and condition','Review manufacturer guide'],['Clean measuring tools','Check blank inventory','Record manual measurements'],['Check battery condition','Inspect keypad housing','Consult official service docs']];
let state=steps.map(a=>a.map(()=>false)),color=0;
function home(){grid.hidden=false;detail.hidden=true;back.hidden=true;grid.replaceChildren();menu.forEach(([name,icon],i)=>{const b=document.createElement('button');b.className='tile';const glyph=document.createElement('b');glyph.textContent=icon;b.append(glyph,document.createTextNode(name));b.onclick=()=>show(i);grid.append(b);});}
function line(text){const el=document.createElement('div');el.className='line';el.textContent=text;detail.append(el);}
function show(i){grid.hidden=true;detail.hidden=false;back.hidden=false;detail.replaceChildren();const title=document.createElement('h3');title.textContent=menu[i][0];detail.append(title);if(i<3){steps[i].forEach((text,j)=>{const l=document.createElement('label'),c=document.createElement('input');c.type='checkbox';c.checked=state[i][j];c.onchange=()=>state[i][j]=c.checked;l.append(c,document.createTextNode(text));detail.append(l);});}
else if(i===3){const colors=['#ff2020','#24ef30','#216ffe','#fff','#000'];const swatch=document.createElement('div');swatch.className='swatch';swatch.style.background=colors[color];const b=document.createElement('button');b.className='secondary';b.textContent='Next color';b.onclick=()=>{color=(color+1)%colors.length;swatch.style.background=colors[color]};detail.append(swatch,b);}
else if(i===4){line('Target: ESP32-2432S028R');line('Firmware: development');line('Hardware data: simulated');}
else {line('Theme: Spectral Neon');line('Offline mode');line('External modules disabled');}}
back.onclick=home;$('reset').onclick=()=>{state=steps.map(a=>a.map(()=>false));color=0;home();};home();

const btn=$('connect'), output=$('serial');
btn.onclick=async()=>{if(!navigator.serial){output.textContent='Web Serial is unavailable in this browser/context. Try Chrome or Edge on a secure website.';return;}
let port, reader, timer;btn.disabled=true;output.textContent='Select your USB serial device.';
try{port=await navigator.serial.requestPort();await port.open({baudRate:115200});reader=port.readable.getReader();output.textContent='Listening for a H3XCORE announcement for 8 seconds…';
let buf='',match=null;const decoder=new TextDecoder();timer=setTimeout(()=>reader.cancel().catch(()=>{}),8000);
while(true){const {value,done}=await reader.read();if(done)break;buf=(buf+decoder.decode(value,{stream:true})).slice(-8192);const found=buf.match(/H3XCORE_ID (\{[^\r\n]+\})/);
if(found){try{const id=JSON.parse(found[1]);if(id.firmware==='H3XCORE'&&id.brand==='Spectral X'){match=id;break;}}catch{}}}
output.textContent=match?'Advertised firmware: H3XCORE\nStatus: '+String(match.status).slice(0,80)+'\nProfile: '+String(match.profile).slice(0,80)+'\nIdentification is not authenticated.':'Unknown firmware — no recognized H3XCORE announcement. No data was written.';
}catch(e){output.textContent='Connection ended: '+String(e.message||e).slice(0,200);}
finally{clearTimeout(timer);if(reader){try{await reader.cancel();}catch{}try{reader.releaseLock();}catch{}}if(port){try{await port.close();}catch{}}btn.disabled=false;}};

// The source repository has no flash manifest; a successful CI deployment adds one.
// Require an explicit board/backup acknowledgment before loading the flashing component.
const ack=$('ack'),area=$('install-area'),note=$('install-note'),availability=$('availability');
let loader=null;
async function manifestCheck(){
 try{
  const response=await fetch('firmware/manifest.json',{cache:'no-store'});
  if(!response.ok)throw Error('No compiled build');
  const manifest=await response.json();
  const expected=[['bootloader.bin',4096],['partitions.bin',32768],['boot_app0.bin',57344],['firmware.bin',65536]];
  if(manifest.name!=='H3XCORE'||manifest.builds?.length!==1||manifest.builds[0].chipFamily!=='ESP32'||manifest.builds[0].parts?.length!==expected.length||
    !expected.every(([name,offset],i)=>manifest.builds[0].parts[i].path===name&&manifest.builds[0].parts[i].offset===offset))throw Error('Unexpected manifest');
  availability.textContent='Experimental build available';availability.classList.add('green');ack.disabled=false;
  note.textContent='Compiler output is available. The board must still be physically verified; installation can overwrite existing firmware.';
 }catch{availability.textContent='Awaiting compiled build';note.textContent='No valid published firmware manifest was found. Run the firmware workflow and publish a successful build.';}
}
ack.addEventListener('change',()=>{
 area.hidden=!ack.checked;
 if(!ack.checked)return;
 if(!loader){
  loader=document.createElement('script');loader.type='module';loader.src='https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module';
  loader.onerror=()=>{note.textContent='Installer component could not load. Use the compiled artifact only with the verified board profile.';area.hidden=true;ack.checked=false;loader.remove();loader=null;};
  document.head.append(loader);
 }
});
manifestCheck();
