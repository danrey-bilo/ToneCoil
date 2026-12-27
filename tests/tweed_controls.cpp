#include "infrastructure/desktop/PluginProcessor.h"
#include "core/audio/ChannelConverter.h"
#include "adapters/web/Command.h"
#include "adapters/web/BridgeValues.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
using namespace tonecoil;
void check(bool ok, const juce::String& message) {
    if (!ok) throw std::runtime_error(message.toStdString());
}

PanelState snapshot(PluginProcessor& processor) {
    PanelState state;
    processor.readPanelState(state);
    check(state.audioWarnings.empty() && state.revisionIssues.empty() && state.audioGraphReady
            && !processor.getFaultedSlot(),"Invalid test signal path");
    return state;
}

void load(PluginProcessor& processor, const InstalledEffect& device, ControlValues values = {}, int copies=1) {
    juce::XmlElement doc("ToneCoil");
    doc.setAttribute("schema",13);
    doc.setAttribute("routing","explicit");
    doc.createNewChildElement("Effect")->setAttribute("id",converter::splitId);
    for (int i=0; i<copies; ++i) {
        auto* slot = doc.createNewChildElement("Effect");
        slot->setAttribute("id",device.id);
        slot->setAttribute("version",device.version);
        slot->setAttribute("revision",device.revision);
        for (const auto& [key,value] : values) {
            auto* field=slot->createNewChildElement("Control");
            field->setAttribute("key",juce::String(key));
            field->setAttribute("value",value);
        }
    }
    const juce::TemporaryFile file(".tonecoilpreset");
    check(doc.writeTo(file.getFile(),juce::XmlElement::TextFormat().withoutHeader()),"Failed to write test chain");
    auto result=processor.loadPreset(file.getFile());
    check(result.wasOk(),device.name+" "+result.getErrorMessage());
}

struct Probe {
    PluginProcessor& processor;
    int rate;
    juce::AudioBuffer<float> block{2,256};
    juce::MidiBuffer midi;
    void render() {
        processor.processBlock(block,midi);
        check(!processor.getFaultedSlot(),"Fault during DSP test");
    }
    void silence(int frames) {
        for(int i=0;i<frames;i+=256) { block.clear(); render(); }
    }
    int echo() {
        silence(rate*2/3);
        int start=-1;
        for(int i=0;i<rate*6/5;i+=256) {
            block.clear();
            if (i==0) block.setSample(0,16,.35f);
            render();
            for(int j=0;j<256;++j) {
                const auto value=block.getSample(0,j);
                check(std::isfinite(value),"Nonfinite echo");
                if(i+j>100 && std::abs(value)>1.e-6f && start<0) start=i+j-16;
            }
        }
        return start;
    }
    double guitar(bool expectedDry) {
        double seconds=0.;
        float mismatch=0.f;
        for(int i=0;i<rate;i+=256) {
            std::array<float,256> input;
            block.clear();
            for(int j=0;j<256;++j) input[j]=.028f*std::sin((i+j)*.07421f);
            block.copyFrom(0,0,input.data(),256);
            const auto time=juce::Time::getHighResolutionTicks();
            render();
            seconds+=double(juce::Time::getHighResolutionTicks()-time)/juce::Time::getHighResolutionTicksPerSecond();
            if (i==0) continue;
            for(int ch=0;ch<2;ch++) for(int j=0;j<256;j++) {
                const auto sample=block.getSample(ch,j);
                check(std::isfinite(sample),"Bypass produced nonfinite sample");
                mismatch=std::max(mismatch,std::abs(input[j]-sample));
            }
        }
        check(expectedDry ? mismatch==0.f : mismatch>1.e-5f,expectedDry?"Bypass was not dry":"Effect remained bypassed");
        return seconds;
    }
};

void testClock(PluginProcessor& processor) {
    check(processor.tempoBpm()==120.,"Unexpected initial BPM");
    processor.tapTempo(10.);
    processor.tapTempo(410.);
    check(processor.tempoBpm()==150.,"Tap timing");
    processor.tapTempo(423.);
    check(processor.tempoBpm()==150.,"Tap bounce");
    processor.tapTempo(810.);
    processor.tapTempo(4810.);
    processor.tapTempo(5310.);
    check(processor.tempoBpm()==120.,"Tap history reset");
    for(double invalid : {-1.,0.,19.9,400.1,std::numeric_limits<double>::quiet_NaN()}) {
        processor.setTempoBpm(invalid);
        check(processor.tempoBpm()==120.,"Invalid BPM accepted");
        check(!web::parseCommand(web::object({{"action","tempo"},{"value",invalid}})),"Invalid bridge tempo");
    }
    processor.setTempoBpm(131.5);
    juce::MemoryBlock state;
    processor.getStateInformation(state);
    processor.newPreset();
    check(processor.tempoBpm()==131.5,"New preset replaced the session tempo");
    processor.setTempoBpm(75.);
    processor.setStateInformation(state.getData(),int(state.getSize()));
    check(processor.tempoBpm()==131.5,"Tempo was not restored");
    processor.setTempoBpm(120.);
}

void testDelay(Probe& probe,const InstalledEffect& device,bool digital,int count) {
    auto& p=probe.processor;
    ControlValues fields{{"Feedback",0.},{"BPMSync",1.},{"BPMMeter",digital?9.:6.}};
    if(digital) { fields["Mix"]=100;fields["Filter"]=14000;fields["Mode"]=1; }
    else fields["Level"]=10;
    p.setTempoBpm(160.);
    load(p,device,fields,count);
    probe.silence(256);
    const auto initial=snapshot(p);
    for(int bpm : {160,120,160}) {
        p.setTempoBpm(bpm);
        const auto expected=int(std::round(60.*probe.rate/bpm))*count;
        const auto measured=probe.echo();
        std::cout<<"echo\t"<<device.name<<'\t'<<count<<'\t'<<probe.rate<<'\t'<<bpm<<'\t'<<expected<<'\t'<<measured<<std::endl;
        check(std::abs(measured-expected)<=count,device.name+" wrong echo");
        const auto now=snapshot(p);
        check(now.presetVersion()==initial.presetVersion() && !now.presetDirty,"Tempo dirtied the preset");
        for (const auto& slot : now.chain)
            check(!slot.controls.contains("BPM"),"Per-slot BPM found");
    }
    if(count==1) {
        const auto id=initial.chain[1].instance;
        p.setSlotBypassed(1,id,true);
        probe.silence(513);
        p.setTempoBpm(120.);
        p.setSlotControl(1,device.id,"BPMMeter",digital?6.:3.,id);
        check(probe.echo()<0,"Bypass leaked a delay");
        p.setSlotControl(1,device.id,"BPMMeter",digital?9.:6.,id);
        p.setSlotBypassed(1,id,false);
        const auto observed=probe.echo();
        check(std::abs(observed-probe.rate/2)<=1,"Delay resumed at stale BPM");
        std::cout<<"resume\t"<<device.name<<'\t'<<probe.rate<<'\t'<<observed<<std::endl;
    }
}

void testComboPreset(Probe& probe,const InstalledEffect& device) {
    auto& p=probe.processor;
    auto uid=snapshot(p).chain.at(1).instance;
    p.setSlotBypassed(1,uid,true);
    probe.silence(1024);
    p.setSlotChoice(1,device.id,"mic.a",2,uid);
    probe.silence(256);
    const std::array<PluginProcessor::ControlEdit,2> pair{{{"mic.a.x",.375},{"mic.a.y",.625}}};
    p.setSlotControls(1,device.id,pair,uid);
    p.setSlotControl(1,device.id,"mic.a.db",-7.5,uid);
    p.setSlotControl(1,device.id,"mic.b.db",-61.,uid);
    p.setTempoBpm(127.25);
    probe.silence(256);
    const auto saved=snapshot(p).chain.at(1);
    check(saved.bypassed && saved.values.at("mic.a")==2 && saved.controls.at("mic.a.x")==.375
            && saved.controls.at("mic.a.y")==.625,"Cabinet edits lost while bypassed");
    check(saved.controls.at("mic.a.db")==-7.5 && saved.controls.at("mic.b.db")==-61.,
          "Independent microphone trims lost while bypassed");
    const juce::TemporaryFile preset(".tonecoilpreset");
    check(p.savePreset(preset.getFile(),false).wasOk(),"Cannot save combo preset");
    const auto text=preset.getFile().loadFileAsString();
    check(!text.contains("tempoBpm") && !text.contains("key=\"BPM\"") && !text.contains("key=\"power\""),
          "Global or obsolete values in combo preset");
    p.newPreset();
    p.setTempoBpm(90.);
    check(p.loadPreset(preset.getFile()).wasOk(),"Cannot reopen combo");
    probe.silence(256);
    const auto state=snapshot(p);
    check(state.chain.size()==2 && state.chain[1].id==device.id && p.tempoBpm()==90.,
          "Recall broke combo or engine clock");
    const auto& restored=state.chain[1];
    check(restored.bypassed && saved.values==restored.values && saved.controls==restored.controls,
          "Recall lost microphone, controls or bypass");
    probe.guitar(true);
    p.setSlotBypassed(1,restored.instance,false);
    probe.guitar(false);
    std::cout<<"recall\t"<<device.name<<"\t1"<<std::endl;
}
}
void checkTweedControls() {
    using namespace tonecoil;
    const juce::TemporaryFile sandbox;
    PackageLibrary library(sandbox.getFile().getChildFile("Library"));
    const auto devices=library.list();
    PluginProcessor processor(library);
    processor.setNonRealtime(true);
    int instances=0,combos=0,echoes=0;
    for(int rate : {48000,44100,96000}) {
        processor.prepareToPlay(rate,256);
        processor.setTrimDb(0,0.f); processor.setTrimDb(1,0.f);
        if(rate==48000)testClock(processor);
        Probe probe{processor,rate};
        for(const auto& dev:devices) {
            if(dev.metadata.collection!="Tweed Custom")continue;
            const auto kind=dev.metadata.panel["equipment"]["kind"].toString();
            check(kind!="cabinet","Standalone Tweed cabinet found");
            if(dev.name.contains("Delay")) {
                const bool digital=dev.name.contains("Digital");
                testDelay(probe,dev,digital,1);++echoes;
                if(digital) {testDelay(probe,dev,true,2);++echoes;}
            }
            if(rate!=48000) continue;
            ++instances;
            if(kind=="combo") {
                ++combos;
                check(dev.metadata.cabinetArt && dev.metadata.equipment,"Missing combo face");
            }
            processor.setTempoBpm(120.);
            load(processor,dev);
            probe.silence(512);
            const auto state=snapshot(processor);
            check(state.chain.size()==2 && state.chain[1].id==dev.id,"One effect must occupy one slot");
            const auto slot=state.chain[1].instance;
            const auto running=probe.guitar(false);
            processor.setSlotBypassed(1,slot,true);
            const auto dry=probe.guitar(true);
            processor.setSlotBypassed(1,slot,false);
            const auto back=probe.guitar(false);
            std::cout<<"bypass\t"<<dev.name<<'\t'<<running<<'\t'<<dry<<'\t'<<back<<std::endl;
            if(kind=="combo") testComboPreset(probe,dev);
        }
        processor.releaseResources();
    }
    check(instances==10 && combos==4 && echoes==9,"Unexpected number of devices or tests");
}
