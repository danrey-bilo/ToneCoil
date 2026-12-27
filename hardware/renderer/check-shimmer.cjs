// Check the cached optical travel, in addition to the logical click tests.
const path=require('node:path');
const fs=require('node:fs');
const root=path.resolve(__dirname,'../..');
const output=path.resolve(process.argv[2]||path.join(root,'out/atelier-checks'));
const {plunger}=require('./test-plunger.cjs');
async function main(){
 fs.mkdirSync(output,{recursive:true});
 const stroke={from:.617,to:.689,threshold:147,travelPixels:56.5*.151,tolerance:.28};
 await plunger('shimmer-mode',output,stroke);
 await plunger('shimmer-bypass',output,stroke);
}
main().catch(e=>{console.error(e);process.exitCode=1;});
