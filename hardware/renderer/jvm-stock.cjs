// Compile the original clean Photo edition pieces for the runtime.
// Every part has its own matte. No legends, controls or dial shadows in the shell.
const path=require('node:path');
const assert=require('node:assert/strict');
const sharp=require('sharp');
const source=path.resolve(__dirname,'../sources/jvm410hjs');
const stock=path.resolve(__dirname,'../art/stock');
sharp.concurrency(1);
(async()=>{
 for(const [name,filename,width,height,edge] of [
     ['jvm-shell','01-cabinet',4000,1756,3200],
     ['jvm-script','marshall',2816,984,1540],
     ['jvm-badge','jvm-badge',816,432,816],
     ['jvm-input','input-jack',352,352,352]
 ]){
    const src=sharp(path.join(source,filename+'.png'));
    const m=await src.metadata();
    assert.equal(m.width,width);assert.equal(m.height,height);assert(m.hasAlpha);
    const out=await src.resize(edge).webp(name==='jvm-shell'
        ?{quality:94,alphaQuality:100,effort:5,smartSubsample:true}
        :{lossless:true,effort:5}).toFile(path.join(stock,name+'.webp'));
    console.log(name,out.width,out.height,out.size);
 }
})().catch(err=>{console.error(err);process.exitCode=1;});
