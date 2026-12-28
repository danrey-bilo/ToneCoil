// A local one-device art comparison. Both views share an isolated test slot.
// Run after the full workshop build so the signed package has been checked.
import { build } from 'esbuild';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import assert from 'node:assert/strict';
const src=fileURLToPath(new URL('.',import.meta.url));
const root=path.resolve(src,'../..');
const label=process.argv[2]||'v3m-212';
function compactStock(slug){
  const layers=['base','leaf','left','right','left-axis','right-axis','left-joint','right-joint',
    'thumb','bush','apron','shade','glint','seat'];
  return [...layers.map(name=>slug+'-'+name),'compact-rubber','compact-badge','paint','brush'];
}
const newHead=label==='mark-iic-plus';
const layers=newHead ? JSON.parse(fs.readFileSync(path.join(src,'../src/modules/hardware/markIICLayers.json'),'utf8')) : {};
const devices={
 'mark-iic-plus':{folder:'Mark-IIC-Plus',brand:'MESA/Boogie',title:'Mark IIC+',voice:'Simul-Class',
   parts:['skirted','key-metal','mark-toggle','mark-power','mark-fader'],
   stock:['paint','brush',...Object.values(layers).flat().map(pass=>pass.file)]},
 'jazz-combo':{folder:'Jazz-Amp-120-Combo',brand:'Velvet Room',title:'Jazz Amp 120 Combo',voice:'120 W · 2 × 12″',
   parts:['jc-dial','v3-power','v3-socket','v3-toggle','silver12','phillips'],
   stock:['paint','brush','jz-face-metal','jz-face-ink','jz-face-shade','jz-shell','jz-corners','jz-studs','jz-wheels','jz-strap','jz-shoes','jz-weave','jz-weave-mid','jz-weave-small','jz-weave-mini','jz-cap-a','jz-cap-b','axial-dynamic-57','axial-dynamic-421','axial-dynamic-441','axial-condenser-84']},
 'vh4':{folder:'Diezel-VH4',brand:'Diezel',title:'VH4',voice:'100 W · 4 CHANNELS',
   parts:['vh-dial','v3-power','key-glass','v3-socket','phillips','v3-toggle'],
   stock:['vh-feet','vh-tubes','vh-return','vh-vent','vh-mount','vh-badge','vh-metal','vh-shade','vh-frame','vh-corners','vh-seat','vh-strap','vh-shoes','paint','brush']},
 'powerball':{folder:'ENGL-Powerball-E645',brand:'ENGL',title:'Powerball E645',voice:'100 W · 6L6GC',
   parts:['power-spear','power-amber','power-key','v3-socket','phillips'],
   stock:['pb-feet','pb-valves','pb-heaters','pb-wire','pb-spill','pb-mount','pb-badge','pb-metal','pb-shade','pb-frame','pb-corners','pb-seat','pb-strap','pb-shoes','paint','brush']},
 'jca100h':{folder:'Jet-City-JCA100H',brand:'Jet City',title:'JCA100H',voice:'100 W · 333',
   parts:['jet','jet-toggle','jet-input','v3-socket','phillips'],
   stock:['jc-frame','jc-corners','jc-feet','jc-metal','jc-shade','jc-vinyl','jc-cord','jc-strap','jc-shoes','jc-seat','jc-glass','jc-gloss','jc-light','paint','brush']},
 'hiamp':{folder:'Hiwatt-DR103',brand:'Hiwatt',title:'DR103 Custom 100',voice:'100 W',
   parts:['paddle','hi-toggle','hi-input','v3-socket','phillips'],
   stock:['hi-feet','hi-panel','hi-frame','hi-return','hi-vinyl','hi-cord','hi-seat','hi-strap','hi-glass','hi-gloss','hi-filament','hi-cleats','paint','brush']},
 'v3m':{folder:'Carvin-V3M',brand:'Carvin',title:'V3M',voice:'50 W · 22 W · 7 W',
   parts:['bar','v3-slide','v3-toggle','v3-power','key-ivory','mains','din5','pv-screw','v3-socket'],
   stock:['v3-cover','v3-panel','v3-feet','v3-contact','v3-strap','v3-grip','v3-cold','v3-heat','v3-red','v3-blue','paint','brush']},
 'sj50':{folder:'Peavey-5150',brand:'Peavey',title:'5150',voice:'120 W',
   parts:['rail','pv-key','pv-power','pv-screw'],stock:['pv-shell','pv-tubes','pv-mesh','pv-depth','pv-jack','pv-script','paint','brush']},
 'jvm410hjs':{folder:'JVM410HJS',brand:'Marshall',title:'JVM410HJS',voice:'Joe Satriani · 100 W',
   parts:['crown','key-mode','jvm-power'],stock:['jvm-shell','jvm-script','jvm-badge','jvm-input','paint','brush']},
 'shimmer':{folder:'Shimmer-Reverb',brand:'ToneCoil',title:'Shimmer Reverb',voice:'Pitch · Reverb',
   parts:['shimmer-knob','shimmer-mode','shimmer-bypass'],
   stock:['shimmer-case','shimmer-lens','shimmer-in','shimmer-out','shimmer-dc','shimmer-ring','paint','brush']},
 'ultimate-octave':{folder:'Ultimate-Octave',brand:'Fulltone',title:'Ultimate Octave',voice:'Fuzz · Octave-Up',
   parts:['octave-bar','octave-voice','octave-bypass','octave-up'],
   stock:['octave-case','octave-lens','octave-in','octave-out','octave-dc','octave-ring','paint','brush']},
 'tube-driver':{folder:'Tube-Driver',brand:'Chandler',title:'Tube Driver',voice:'Real Tube Overdrive',
   parts:['driver-cap','driver-foot'],stock:['driver-enamel','driver-sides','driver-lens','paint','brush']},
 'metal-zone':{folder:'MT-2',brand:'BOSS',title:'MT-2',voice:'Metal Zone',
   parts:['compact-mt','compact-dist','band','inner'],
   stock:[...compactStock('metal-zone'),'metal-zone-board',...Array.from({length:4},(_,i)=>'metal-zone-nut-'+i)]},
 'od-1':{folder:'OD-1',brand:'BOSS',title:'OD-1',voice:'Over Drive',
   parts:['compact-od'],
   stock:compactStock('od-1')},
 'ds-1':{folder:'DS-1',brand:'BOSS',title:'DS-1',voice:'Distortion',
   parts:['compact-grip','compact-level'],
   stock:compactStock('ds-1')},
 'mesa-cab':{folder:'Mesa-Rectifier-Standard-Slant',brand:'Mesa/Boogie',title:'Rectifier Standard Slant',voice:'4 × 12″ · Celestion Vintage 30',
   parts:['mesa-v30-nw','mesa-v30-se','mesa-v30-ne','mesa-v30-sw'],
   stock:['recto-shell','recto-stipple','recto-cord','recto-shade','recto-caps','recto-rivets','recto-boots','recto-board',
    'recto-weave','recto-weave-mid','recto-weave-small','recto-weave-mini','axial-dynamic-57','axial-dynamic-421','axial-condenser-84']},
 'hiwatt-cab':{folder:'Hiwatt-SE4123',brand:'Hiwatt',title:'SE4123',voice:'4 × 12″ · Fane',
   parts:['fane12-nw','fane12-se','fane12-ne','fane12-sw','phillips'],
   stock:['se-shell','se-cord','se-weave','se-weave-mid','se-weave-small','se-weave-mini','se-board','se-shade',
    'axial-dynamic-57','axial-vintage-dynamic-20']},
 'satch-60':{folder:'Satch-60',brand:'Satch',title:'60',voice:'4 × 12″ · G12T-75',
   parts:['ceramic12','ceramic12-ne','ceramic12-sw','ceramic12-se'],
   stock:['s60-shell','s60-plate','s60-shade','s60-print','s60-cloth','s60-board','s60-cups',
    's60-script','s60-script-shadow','axial-dynamic-57','axial-dynamic-421']},
 'satch-green':{folder:'Satch-Green',brand:'Satch',title:'Green',voice:'4 × 12″ · G12M',
   parts:['green12-nw','green12-ne','green12-sw','green12-se'],
   stock:['sg-shell','sg-piping','sg-board','sg-cloth','sg-cloth-small','sg-recess','sg-script','sg-script-shadow',
    'axial-dynamic-57','axial-dynamic-421','axial-dynamic-441','axial-condenser-84']},
 'v3m-212':{folder:'Carvin-212V',brand:'Carvin',title:'212V',voice:'2 × 12″',
   source:['carvin-open.png','carvin-grille.png','carvin-badge.png']},
 'super-sonic':{folder:'Super-Sonic',brand:'Fender',title:'Super-Sonic 60',voice:'1 × 12″',
   parts:['vintage30','phillips','radio','mark-power'],stock:['paint','brush','pilot','sonic-silver','sonic-strap','sonic-boot','sonic-buckle','sonic-heads','sonic-contact','axial-dynamic-57','axial-dynamic-421','axial-dynamic-441','axial-condenser-84'],tweed:['jack']},
 'mark-iii':{folder:'Mark-III',brand:'MESA/Boogie',title:'Mark III',voice:'1 × 12″',
   parts:['shadow12','phillips','skirted','key-metal','mark-toggle','mark-power','mark-fader'],stock:['paint','brush','mark-pair','mark-mains'],
   tweed:['jack']}
};
const levels=process.argv.includes('--mic-levels');
if(levels)assert.equal(label,'jazz-combo','The level study uses the Jazz combo fixture');
const studyFile=path.join(src,'studies',label+'.json');
const study=fs.existsSync(studyFile)?JSON.parse(fs.readFileSync(studyFile,'utf8')):null;
if(study){
  const layerFile=study.cabinet?'cabinetLayers.json':'studyLayers.json';
  const views=JSON.parse(fs.readFileSync(path.join(src,'../src/modules/hardware',layerFile),'utf8'))[label];
  const files=Object.values(views).flat().flatMap(pass=>[pass.file,...(pass.sizes||[]).map(width=>pass.file+'-w'+width)]);
  devices[label]={...study,stock:['paint','brush',...files,...(study.stock||[])]};
}
const device=devices[label];
assert(device,'Choose a reviewed model for an offline comparison');
const folder=levels?'Jazz-Amp-120-Mic-Levels':device.folder;
const output=path.resolve(process.env.TONECOIL_COMPARISON_OUTPUT||path.join(root,'out'),folder);
const base=path.resolve(process.env.TONECOIL_ATELIER_OUTPUT||path.join(root,'out/Atelier'),'assets');
const source=name=>fs.readFileSync(path.join(src,name),'utf8');
const read=name=>fs.readFileSync(path.join(base,name));
function data(name){
 const mime={webp:'image/webp',png:'image/png',woff2:'font/woff2'}[path.extname(name).slice(1)];
 assert(mime);
 return 'data:'+mime+';base64,'+read(name).toString('base64');
}
const slot=JSON.parse(source('../../hardware/fixtures/'+label+'.json'));
const head=label==='jazz-combo'?'amplifier':'equipment';
if(!newHead && !study){
  slot.equipmentUrl=data('equipment/'+label+'/'+head+'.webp');
  slot.equipmentSpritesUrl=data('equipment/'+label+'/'+(head==='amplifier'?'amplifier-':'')+'sprites.webp');
}
if(slot.panel.equipment.kind==='combo'){
  slot.cabinetUrl=data('equipment/'+label+'/cabinet.webp');
  slot.cabinetSpritesUrl=data('equipment/'+label+'/cabinet-sprites.webp');
}
const names=device.source||[];
const art=Object.fromEntries(names.map(name=>[name,data('hardware/stock/212v/'+name)]));
const assets={};
for(const [prefix,list] of [['hardware/stock/',device.stock],['hardware/parts/',device.parts],['tweed-custom/hardware/',device.tweed]]){
  for(const name of list??[]){
    const file=prefix+name+'.webp';
    assets['/factory/'+file]=data(file);
  }
}
if (slot.fields.some(field => field.key === 'mic.a.db')) {
  for (const name of ['stock/paint', 'stock/brush', 'parts/phillips']) {
    const file = 'hardware/' + name + '.webp';
    assets['/factory/' + file] ??= data(file);
  }
}
// Embed only display resources owned by this model. Use the same keys as
// the application so zoom and the Green grille threshold work offline.
const index=name=>JSON.parse(source('../src/modules/hardware/'+name+'.json'));
const surfaces=index('surfaceSizes'), fittings=index('fittings');
const rows=index('rowSizes'), atlases=index('atlasSizes');
function addDisplay(name) {
  const file='hardware/display/'+name+'.webp';
  assets['/factory/'+file]=data(file);
}
for (const folder of ['stock','parts']) {
  for (const id of device[folder]??[]) {
    const key=folder+'/'+id;
    if (surfaces[key]) {
      addDisplay(key);
      if (surfaces[key].length===4) addDisplay(key+'-small');
    }
    if (folder==='stock' && fittings[id]) addDisplay('fittings/'+id);
    if (folder==='parts') {
      if (rows[id]) {
        for (let row=0; row<8; ++row) addDisplay('rows/'+id+'-'+row);
      } else if (atlases[id]) addDisplay(id);
    }
  }
}
if (label==='jazz-combo') addDisplay('stock/jz-shell-head');
const microphones={};
if (!newHead && (!study || study.cabinet)) for(const folder of ['hardware/mics','tweed-custom/mics'])for(const filename of fs.readdirSync(path.join(base,folder))){
  if(study?.mics && !study.mics.includes(filename.slice(0,-5)))continue;
  if(filename.endsWith('.webp'))microphones[filename.slice(0,-5)]=data(folder+'/'+filename);
}
const bundle=await build({
  entryPoints:[path.join(src,study?.cabinet?'CabinetProof.tsx':study?'StudyProof.tsx':newHead?'MarkIICProof.tsx':levels?'micLevels.tsx':'compare.tsx')],bundle:true,format:'iife',target:'es2022',
  jsx:'automatic',minify:true,write:false,outfile:path.join(output,'proof.js'),
  define:{'process.env.NODE_ENV':'"production"'},
  loader:{'.woff2':'dataurl','.webp':'dataurl','.svg':'dataurl','.png':'dataurl'},
  legalComments:'inline',charset:'utf8',
  plugins:[{name:'embedded-assets',setup(b){
    b.onResolve({filter:/^\.\/hardwareFiles$/},()=>({path:path.join(src,'embeddedHardware.ts')}));
    b.onLoad({filter:/Carvin212\.tsx$/},args=>{
      const contents=fs.readFileSync(args.path,'utf8').replace(/stock\+'([^']+)'/g,(_match,name)=>{
        return 'window.proofShell['+JSON.stringify(name)+']';
      });
      return {contents,loader:'tsx'};
    });
    b.onLoad({filter:/CompactHardware\.tsx$/},args=>{
      const before=fs.readFileSync(args.path,'utf8');
      const contents=before.replace("return '/factory/hardware/stock/'+name+'.webp';",
        "return window.proofAssets['/factory/hardware/stock/'+name+'.webp'];");
      assert.notEqual(contents,before);
      return {contents,loader:'tsx'};
    });
    b.onLoad({filter:/Instrument\.tsx$/},args=>{
      const contents=fs.readFileSync(args.path,'utf8')
        .replace(/\('(\/factory\/hardware\/stock\/[\w-]+\.webp)'\)/g, 'window.proofAssets["$1"]');
      return {contents,loader:'tsx'};
    });
    b.onLoad({filter:/lighting\.ts$/},args=>{
      const before=fs.readFileSync(args.path,'utf8');
      const contents=before.replace('return { file, columns,','return { file:window.proofAssets[file]??file, columns,');
      assert.notEqual(contents,before);
      return {contents,loader:'ts'};
    });
    b.onLoad({filter:/Faceplate\.tsx$/},args=>{
      const before=fs.readFileSync(args.path,'utf8');
      const contents=before.replace(/href=\{('\/factory\/hardware\/stock\/'\s*\+\s*\w+\s*\+\s*'\.webp')\}/g,
        'href={window.proofAssets[$1]}')
        .replace("href={file}", "href={window.proofAssets[file]??file}");
      assert.notEqual(contents,before);
      return {contents,loader:'tsx'};
    });
    b.onLoad({filter:/MicrophoneRig\.tsx$/},args=>{
      const contents=fs.readFileSync(args.path,'utf8').replace('const file=bodies[name]?.[0];',
        'const file=bodies[name]?.[0]; if(window.proofMics[file]) return window.proofMics[file];');
      return {contents,loader:'tsx'};
    });
  }}]
});
const css=bundle.outputFiles.find(f=>f.path.endsWith('.css')).text;
let js=bundle.outputFiles.find(f=>f.path.endsWith('.js')).text;
for(const font of ['title','controls']){
  const name='tweed-custom/'+font+'.woff2';
  js=js.replaceAll('/factory/'+name,data(name));
}
// A plugin may already have converted an atlas lookup inside a CSS url().
for(const key of Object.keys(assets)){
  const quoted=JSON.stringify(key),lookup='window.proofAssets['+quoted+']';
  js=js.replaceAll(quoted,(_value,offset,source)=>
    source.slice(0,offset).endsWith('window.proofAssets[') ? quoted : lookup);
}
assert(!js.includes('window.proofAssets[window.proofAssets['));
assert(!js.includes('url(window.proofAssets['),'CSS image source stayed in a string');
const header='window.proofAssets='+JSON.stringify(assets)+';window.proofModel='+JSON.stringify(device)+';'+'window.ToneCoilArt='+JSON.stringify({slots:{[label]:slot},finishes:{}})+
  ';window.proofShell='+JSON.stringify(art)+';window.proofMics='+JSON.stringify(microphones)+';';
const activate=study ? 'window.ToneCoilArt.slots['+JSON.stringify(label)+'].equipmentUrl=window.proofAssets["/factory/hardware/stock/'+study.shell+'.webp"];' : newHead ? "window.ToneCoilArt.slots['mark-iic-plus'].equipmentUrl=window.proofAssets['/factory/hardware/stock/mi2-front-shell.webp'];" : '';
const content=(source('preview.js')+'\n'+header+activate+'\n'+js).replace(/<\/script/gi,'<\\/script');
const html='<!doctype html><html lang="ru"><meta charset="utf-8">'+
 '<meta name="viewport" content="width=device-width,initial-scale=1">'+
 '<meta name="color-scheme" content="dark"><title>'+device.brand+' '+device.title+' · ToneCoil</title><style>'+css+
 '</style><body><div id="root"></div><script>'+content+'</script></body></html>';
fs.mkdirSync(output,{recursive:true});
fs.writeFileSync(path.join(output,folder+'.html'),html);
console.log(folder+' ·',Buffer.byteLength(html),'bytes · standalone HTML');
