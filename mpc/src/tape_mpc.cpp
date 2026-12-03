#include "mpc_plugin.h"
#include "../../source/tapedrive_dsp.h"
#include <array>
using namespace JerzyAudio;
class TapeMPC final: public mpc::Plugin {
    TapeDriveParams p;
    TapeDriveDSP<float> dsp;
    std::array<double*,18> fields{};
    size_t count=0;
    static mpc::PluginInfo description(){
        mpc::PluginInfo i; i.name="Tape Drive MPC"; i.vendor="Jerzy Audio";
        i.uniqueId=MPC_FOURCC('J','T','D','M'); i.version=1000; return i;
    }
    void bind(double& v,mpc::Param param){fields.at(count++)=&v; addParam(param);}
    void percent(double& v,const char* id,const char* name){bind(v,mpc::floatParam(id,name,0,100,float(v*100),"%",1));}
    void toggle(double& v,const char* id,const char* name){bind(v,mpc::boolParam(id,name,v>=.5));}
public:
    TapeMPC():mpc::Plugin(description()){
        percent(p.sat,"sat","Tape Sat");
        bind(p.level,mpc::floatParam("level","Level",-24,12,float(-24+36*p.level),"dB",1));
        percent(p.dry,"dry","Dry");
        toggle(p.gainMode,"gain","Gain");
        bind(p.shift,mpc::intParam("shift","Shift",0,2,1));
        toggle(p.bypass,"bypass","Bypass");
        bind(p.hpfCutoff,mpc::logParam("hpf","HPF",20,2000,20,"Hz",0));
        bind(p.hpfRes,mpc::floatParam("hpf_res","HPF Res",.5,12,float(.5+11.5*p.hpfRes),"Q",2));
        bind(p.lpfCutoff,mpc::logParam("lpf","LPF",1000,20000,20000,"Hz",0));
        bind(p.lpfRes,mpc::floatParam("lpf_res","LPF Res",.5,12,float(.5+11.5*p.lpfRes),"Q",2));
        percent(p.wowFlutter,"wow","Wow");
        bind(p.preampMode,mpc::choiceParam("preamp","Preamp",{"Off","Tube","Transistor"},0));
        percent(p.preampDrive,"preamp_drive","Preamp Drive");
        percent(p.flutter,"flutter","Flutter");
        percent(p.tapeAge,"age","Tape Age");
        percent(p.optoAmount,"opto","Opto Comp");
        bind(p.optoMakeup,mpc::floatParam("makeup","Opto Makeup",-12,12,0,"dB",1));
        toggle(p.optoBypass,"opto_bypass","Opto Bypass");
    }
    void prepare(double sr,int) override {dsp.prepare(sr,2);}
    void reset() override {dsp.reset();}
    void process(mpc::ProcessContext& ctx) override {
        for(size_t i=0;i<count;++i){const float v=getNormalised(int(i));if(std::isfinite(v))*fields[i]=std::clamp(double(v),0.,1.);}
        if(ctx.numFrames<=0||ctx.numOutputs<=0||!ctx.outputs)return;
        const float* in[2]={ctx.inputs&&ctx.numInputs>0?ctx.inputs[0]:nullptr,ctx.inputs&&ctx.numInputs>1?ctx.inputs[1]:nullptr};
        float* out[2]={ctx.outputs[0],ctx.numOutputs>1?ctx.outputs[1]:nullptr};
        double a,b,c,d; dsp.process(in,out,std::min(2,ctx.numOutputs),ctx.numFrames,p,a,b,c,d);
    }
};
MPC_PLUGIN_ENTRY(TapeMPC)
