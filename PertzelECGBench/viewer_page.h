#pragma once
#include <Arduino.h>
static const char VIEWER_HTML[] PROGMEM = R"ECG_STUDIO(<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <meta name="theme-color" content="#0a101c">
  <title>Pertzel Lab ECG Studio · Live monitor</title>
  <style>
:root {
  color-scheme: dark;
  --bg:#090e19;
  --body:#101929;
  --plate:#111d30;
  --edge:#2d405a;
  --muted:#a6b7cf;
  --faint:#8da2bd;
  --text:#eef5ff;
  --signal:#70f4cf;
  --optical:#8bbdff;
  --ice:#81cfff;
  --violet:#bdadff;
  --amber:#ffd69a;
  --display:"Barlow Semi Condensed",Bahnschrift,"Segoe UI",sans-serif;
  --sans:Inter,"Segoe UI",Arial,sans-serif;
  --mono:"IBM Plex Mono","Cascadia Mono",Consolas,monospace;
}
*{box-sizing:border-box}
[hidden]{display:none!important}
body{margin:0;min-height:100vh;color:var(--text);font:15px/1.45 var(--sans);font-variant-numeric:tabular-nums;
  background:radial-gradient(ellipse at 80% -8%,#2a2950 0,transparent 40rem),radial-gradient(ellipse at -8% 22%,#12303c 0,transparent 39rem),var(--bg)}
h1,h2,h3,p,dl,dd{margin:0}
button,select,input{font:inherit;color:inherit}
button,select{min-height:39px;border:1px solid #435975;border-radius:7px;padding:8px 15px;background:#18283c;font-size:13px;font-weight:650;cursor:pointer}
button:hover:enabled,select:hover{background:#243d55;border-color:#83a6c6}
button:focus-visible,select:focus-visible,input:focus-visible,a:focus-visible,canvas:focus-visible{outline:2px solid var(--ice);outline-offset:3px}
button:disabled,input:disabled{opacity:.45;cursor:default}
.primary{background:var(--signal);border-color:var(--signal);color:#0b2623;box-shadow:0 0 20px #42e3bb15}
.primary:hover:enabled{color:#041915;background:#a4ffe6;border-color:#a4ffe6}
.flat{background:transparent}.stop{color:var(--amber);border-color:#9f7957;background:#362921}
a{color:var(--ice);text-underline-offset:3px}
.brand{background:radial-gradient(ellipse at 9% 0,#153a40b0,transparent 44%),linear-gradient(105deg,#0b1721,#10182b 65%,#22243c);border-bottom:1px solid #34505b}
.brand-inner,main{max-width:1550px;margin:auto;padding-inline:clamp(16px,3.7vw,62px)}
.brand-inner,.wordmark,.link-status,.lead,.group,.actions,.source-line,.channel,.trackhead,.row,.insptitle,.transport,.channel-tools,#scaleControl{display:flex;align-items:center}
.brand-inner{min-height:90px;justify-content:space-between;gap:12px}
.wordmark{gap:16px}
.wordmark h1{font-size:clamp(33px,4.1vw,56px);line-height:.97;white-space:nowrap}
.wordmark h1 small{display:block;margin:0 0 5px 2px;color:#91dfd1;font:650 11px/1.15 var(--mono);letter-spacing:.15em;text-transform:uppercase}
.mark{display:grid;place-items:center;width:32px;height:26px;background:#132c39;color:var(--signal);border:1px solid #398170;border-radius:6px 2px}
.mark svg{width:24px;height:19px}
.link-status{gap:8px;color:#c4d3e8;font:11px var(--mono)}
.link-status::before{content:"";width:6px;height:6px;border:1px solid #a3b1c6;border-radius:50%}
.link-status[data-status="receiving"]::before{background:var(--signal);border-color:var(--signal);box-shadow:0 0 8px var(--signal)}
.link-status[data-status="waiting"]::before,.link-status[data-status="stale"]::before{background:var(--amber);border-color:var(--amber)}
main{padding-top:clamp(15px,2.5vh,27px);padding-bottom:28px}
.lead{justify-content:space-between;gap:16px;margin-bottom:15px}
.atlas{width:clamp(230px,48vw,700px);margin-right:auto;padding:6px 12px 2px;border-left:1px solid #38566a;border-right:1px solid #395276;background:linear-gradient(90deg,#11263180,#1a274867);border-radius:2px}
.atlas>div{display:flex;align-items:center;justify-content:space-between;color:#b0cbe0;font:10px var(--mono);letter-spacing:.07em}
.atlas canvas{display:block;width:100%;height:31px;cursor:crosshair;touch-action:pan-y}
h1{font:650 clamp(42px,5.1vw,78px)/.96 var(--display);letter-spacing:-.067em}
h1 span{font-weight:350;color:#bbd2ee}
.actions,.group{gap:8px;flex-wrap:wrap}
.sources{display:flex;gap:6px;margin-bottom:16px;padding:4px;border:1px solid #31445d;border-radius:10px;background:#0a1220cb;width:max-content;max-width:100%}
.sources button{min-height:32px;padding:5px 13px;border:1px solid transparent;border-radius:6px;background:transparent;color:#b1c0d4;white-space:nowrap}
.sources button[aria-pressed="true"]{color:#e9fbff;border-color:#415e79;background:linear-gradient(120deg,#263e50,#202e49)}
.sources button[aria-pressed="true"]::before{content:"";display:inline-block;vertical-align:2px;width:5px;height:5px;margin-right:7px;border-radius:50%;background:var(--signal)}
.desk{display:grid;grid-template-columns:minmax(0,1fr) clamp(246px,23vw,305px);gap:16px;align-items:start}
.plate,.sidepanel,.instrument{min-width:0;border:1px solid var(--edge);border-radius:15px;overflow:hidden}
.plate{background:#0f1a29;box-shadow:0 12px 36px #0003}
.charthead{padding:15px 21px 12px;display:flex;align-items:center;justify-content:space-between;gap:10px;
  border-bottom:1px solid #31445b;background:linear-gradient(110deg,#1c3441 0,#1a2a44 62%,#27263f)}
.source{color:#a1e1dc;font:600 11px/1.4 var(--mono);letter-spacing:.045em}
.source::before{content:"";width:6px;height:6px;margin:0 8px 1px 0;background:currentColor;display:inline-block;transform:rotate(45deg)}
.source[data-mode="reference"]{color:#a9caff}.source[data-mode="test"]{color:#c7bcff}.source[data-mode="live"]{color:var(--signal)}
h2{font:570 clamp(23px,2.3vw,34px)/1.1 var(--display);letter-spacing:-.04em;overflow-wrap:anywhere}
.charthead h2{margin-top:3px}
.state{padding:4px 9px;border:1px solid #54617a;border-radius:40px;font:11px var(--mono);color:#d9e8f8;white-space:nowrap}
.telemetry{display:grid;grid-template-columns:1fr 1fr 1.1fr;border-bottom:1px solid var(--edge);background:linear-gradient(110deg,#132732,#17243a)}
.metric{min-width:0;padding:12px clamp(11px,1.6vw,22px);border-right:1px solid #304459}.metric:last-child{border-right:0}
.metric-label{color:#aec2d7;font:500 10px/1.3 var(--mono);text-transform:uppercase;letter-spacing:.10em}
.reading{margin-top:3px;display:flex;align-items:baseline;flex-wrap:wrap;gap:5px;color:var(--signal);font:500 clamp(17px,2vw,32px)/1.12 var(--display);letter-spacing:-.04em}
.reading small{color:#bed0e1;font:10px var(--mono);letter-spacing:0}
.metric.optical .reading{color:var(--optical)}.metric.neutral .reading{color:#e2edfc}
.track{padding:12px 14px 1px;background:radial-gradient(ellipse at 28% 40%,#102a32 0,transparent 80%),#0a1824}
.track.p{border-top:1px solid #263d51;background:radial-gradient(ellipse at 35% 40%,#172541 0,transparent 80%),#101b2a}
.trackhead,.row,.insptitle,.transport{justify-content:space-between;gap:8px}
.trackhead{padding:0 4px}.channel{gap:8px;color:var(--signal);font:600 12px var(--sans)}
.p .channel{color:var(--optical)}.swatch{width:15px;height:2px;background:currentColor;box-shadow:0 0 6px currentColor}
.val,.mini,.clock{font:11px var(--mono);color:#afc5d8}
.channel-tools,#scaleControl{gap:6px}#scaleControl{font-size:11px;color:var(--muted)}
#adcScale{min-height:25px;font:11px var(--mono);padding:2px 4px}
.track canvas{width:100%;height:clamp(112px,17vh,190px);display:block;cursor:crosshair;touch-action:pan-y}
.plate[data-channels="1"] #wave1{height:clamp(200px,32vh,385px)}
.overview{padding:10px 19px 1px;border-top:1px solid var(--edge);background:#101e2f}
.overview label,.transport label{font-size:12px;color:#afc2d7}
input[type=range]{width:100%;accent-color:var(--signal);margin:4px 0 0;height:17px;cursor:pointer}
.transport{padding:4px 19px 12px;flex-wrap:wrap;background:#101e2f}
.transport button,.transport select,.tools button{min-height:32px;padding:4px 10px;font-size:12px}
aside{min-width:0;display:grid;gap:12px}
.instrument{position:relative;background:radial-gradient(ellipse at 80% 6%,#2b3456 0,transparent 75%),linear-gradient(150deg,#142a39,#142035 64%,#1c2039)}
.instrument::before{content:"";display:block;position:absolute;top:0;left:24px;right:24px;height:1px;background:linear-gradient(90deg,transparent,#a2ecff,#baacff,transparent)}
.instrument h3{padding:14px 17px 0;color:#d8e9ff;font:600 12px var(--mono);text-transform:uppercase;letter-spacing:.13em}
.dial{position:relative;width:100%;height:clamp(139px,17vh,191px);margin:-2px auto 0}
.dial canvas{width:100%;height:100%;display:block}
.dial-readout{position:absolute;inset:0;display:flex;align-items:center;justify-content:center;flex-direction:column;pointer-events:none;padding-top:8px}
.dial-readout strong{color:#eefcff;text-shadow:0 0 18px #83dcff24;font:550 clamp(39px,4.8vw,66px)/.98 var(--display);letter-spacing:-.065em}
.dial-readout span{color:#aacadd;font:11px var(--mono);letter-spacing:.07em}
.instrument-foot{display:grid;grid-template-columns:1fr 1fr;border-top:1px solid #344662;border-bottom:1px solid #344662;margin:0 15px}
.instrument-foot div{padding:7px 3px}.instrument-foot div+div{border-left:1px solid #344662;padding-left:12px}
.instrument-foot span{display:block;color:var(--muted);font:10px var(--mono)}.instrument-foot b{font:600 16px var(--display);color:#e1f1ff}
#measureBasis{padding:8px 16px 12px;color:#c1d1e1;font-size:11.5px;line-height:1.4}
.sidepanel{padding:13px 16px;background:linear-gradient(145deg,#152337,#101a2b)}
h3{font:550 17px/1.2 var(--display);letter-spacing:-.015em}
.metrics{display:grid;grid-template-columns:minmax(0,1fr) auto;gap:5px 6px;margin-top:10px;font-size:12px}
.metrics dt{color:var(--muted)}.metrics dd,.insptitle span{font:12px var(--mono);text-align:right}
.metrics dd[data-alert="true"]{color:var(--amber)}
.adc-meter{margin-top:10px}.meter-track{height:5px;position:relative;background:repeating-linear-gradient(to right,#354c63 0 calc(6.25% - 1.5px),transparent calc(6.25% - 1.5px) 6.25%)}
.meter-track i{position:absolute;top:0;bottom:0}#adcEnvelope{background:var(--signal);min-width:1px}#adcTick{background:white;width:2px;transform:translateX(-50%)}
.endpoints{display:flex;justify-content:space-between;font:10px var(--mono);color:var(--muted);padding-top:4px}
.summary{margin-top:7px;color:#b9c9db;font-size:12px;line-height:1.45;overflow-wrap:anywhere}.tools{margin-top:10px}
.notice,.provenance{font-size:12px;color:#b3cbd9;margin-top:12px}.notice:empty{display:none}
.provenance{border-top:1px solid var(--edge);padding-top:10px;color:var(--faint)}
#file{display:none}
dialog{color:var(--text);background:linear-gradient(130deg,#1b3045,#172139);border:1px solid #647896;border-radius:16px;padding:23px;width:min(465px,94vw)}
dialog::backdrop{background:#020813ce}dialog p{color:#c2d2e3;margin:10px 0 14px}dialog label{display:block;color:var(--muted)}dialog select{width:100%;margin:5px 0 10px}dialog .close-row{margin-top:14px}
@media(max-width:850px){.desk{grid-template-columns:minmax(0,1fr) 216px;gap:9px}.track{padding-inline:6px}.sidepanel{padding:11px}.metric{padding:10px 9px}.sources{margin-bottom:10px}}
@media(max-width:850px){.atlas{display:none}}
@media(max-width:720px){
  .desk{grid-template-columns:minmax(0,1fr);gap:10px}aside{display:contents}
  .instrument{grid-row:1;display:grid;grid-template-columns:83px 1fr 1fr;grid-template-rows:auto auto;align-items:center;padding:8px 13px;column-gap:11px}
  .instrument h3{grid-column:2;grid-row:1;padding:0;align-self:end;font-size:10px}
  .dial{grid-row:1/3;grid-column:1;height:66px;margin:0}.dial-readout{padding-top:4px}.dial-readout strong{font-size:24px}.dial-readout span{font-size:8px;letter-spacing:0}
  .instrument-foot{grid-column:3;grid-row:1/3;display:block;margin:0;border:0;border-left:1px solid var(--edge);padding-left:12px}
  .instrument-foot div,.instrument-foot div+div{padding:1px 0;border:0}.instrument-foot div+div{display:none}
  #measureBasis{grid-column:2;grid-row:2;padding:2px 0 0;font-size:10px;align-self:start}
  .plate{grid-row:2}.sidepanel{padding:12px 15px}
  .brand-inner,main{padding-inline:14px}.brand-inner{min-height:42px}.lead{margin-bottom:12px}h1{font-size:46px}
  .track canvas{height:136px}.plate[data-channels="1"] #wave1{height:196px}
}
@media(max-width:490px){
  main{padding-top:15px}.lead{gap:6px;align-items:center}h1{font-size:clamp(29px,8.3vw,41px);white-space:nowrap}.lead .actions{gap:4px;flex-wrap:nowrap}.lead button{min-height:33px;font-size:11px;padding:5px 7px}
  .sources{width:100%;gap:2px}.sources button{min-width:0;flex:1;padding:4px 3px;font-size:11px}.sources button[aria-pressed="true"]::before{margin-right:4px}
  .metric{padding:9px 7px}.metric-label{font-size:8px;letter-spacing:.025em}.reading{font-size:clamp(14px,3.8vw,19px);gap:3px}.reading small{font-size:8px}
  .charthead{padding:10px 12px}.source{font-size:9px}.state{padding:3px 6px;font-size:9px}
  .instrument{grid-template-columns:70px 1fr 73px;padding:5px 8px;column-gap:7px}.instrument-foot{padding-left:7px}.instrument-foot span{font-size:9px}.instrument-foot b{font-size:13px}
  .val{font-size:9px}.plate[data-channels="1"] #r1{display:none}.trackhead{padding:0 3px}.channel{font-size:11px}
  .transport{padding:3px 10px 9px}.overview{padding:8px 10px 0}.transport .group{gap:5px}.transport button,.transport select{font-size:11px;padding:3px 6px}.clock{font-size:10px}
}
@media(max-width:350px){.brand-inner,main{padding-inline:9px}.metric{padding-inline:5px}.instrument{grid-template-columns:61px 1fr 67px}.source::before{margin-right:4px}.lead button{padding-inline:5px}}

#signalDialog{width:min(760px,96vw);max-height:94dvh;overflow:auto;padding:clamp(15px,3vw,30px);background:radial-gradient(ellipse at 4% 0,#163839,transparent 55%),linear-gradient(135deg,#112232,#141e32);border-color:#587477}
.signal-heading,.signal-state,.signal-trackhead,.signal-axis,.signal-actions{display:flex;align-items:center;justify-content:space-between;gap:12px}
.signal-heading h2{font:550 clamp(28px,5vw,43px)/1.12 var(--display);letter-spacing:-.04em}
.signal-origin{display:block;color:#94dfd2;font:650 11px var(--mono);margin-bottom:5px;letter-spacing:.07em}
.signal-state{margin:18px 0 10px;flex-wrap:wrap;gap:3px 12px}
#previewState{font:600 14px var(--sans);color:#9de8d4}#previewState[data-alert=true]{color:#ffca87}
#previewClock,.signal-axis,.signal-actions>span{color:#b4c6d5;font:12px var(--mono)}
.signal-scope{background:#091822;border:1px solid #34525b;border-radius:9px;overflow:hidden}
.signal-trackhead{padding:9px 12px;color:var(--signal);font:600 12px var(--mono)}
.signal-trackhead div{display:flex;gap:3px}.signal-trackhead button{min-height:30px;padding:4px 11px;background:transparent;color:#b2bdcf;border-color:#354756;font:600 12px var(--sans)}
.signal-trackhead button[aria-pressed=true]{background:#174139;color:#a8f9e0;border-color:#46786a}
#previewWave{display:block;width:100%;height:clamp(125px,23vh,205px)}
.signal-axis{padding:6px 12px 9px;gap:5px;font-size:10px}
.signal-metrics{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));margin:14px 0;border:1px solid #344959;border-radius:8px;overflow:hidden;background:#101f2b}
.signal-metrics>div{padding:10px 14px;border-bottom:1px solid #30434d;border-right:1px solid #30434d}
.signal-metrics dt{color:#b8c6d6;font-size:12px}.signal-metrics dd{color:#edf8f6;font:550 clamp(22px,3.6vw,30px)/1.25 var(--display);letter-spacing:-.035em}
.signal-metrics small{color:#91a8b8;font:10px var(--mono)}.signal-metrics dd[data-alert=true]{color:#ffca87}
.signal-actions{flex-wrap:wrap;margin-top:15px}.signal-actions>span{line-height:1.5}
@media(max-width:480px){#signalDialog{padding:15px}.signal-metrics{grid-template-columns:repeat(2,minmax(0,1fr));margin:8px 0}.signal-metrics>div{padding:6px 10px}.signal-state{margin:11px 0 6px}.signal-actions{margin-top:9px}.signal-actions>span{font-size:10px}.signal-trackhead{padding:5px 8px}}

.source-tools,.beat-head,.beat-foot,.beat-controls{display:flex;align-items:center;justify-content:space-between;gap:10px}
.source-tools{margin-bottom:14px}.source-tools .sources{margin-bottom:0}
#focusView{flex:none;min-height:31px;padding:4px 12px;font-size:12px;color:#c3dadf}
#focusView[aria-pressed=true]{border-color:var(--signal);color:var(--signal)}
#quickRecord::before{content:"";display:inline-block;background:currentColor;width:7px;height:7px;border-radius:50%;margin-right:7px}
#beatPanel{padding:13px 19px 11px;border-top:1px solid #464360;background:linear-gradient(100deg,#192436,#211f36)}
.beat-head h3{color:#efebff;font-size:18px}.beat-head p{margin:4px 0 0;color:#b9b5d3;font:12px/1.3 var(--sans)}
.beat-duration{white-space:nowrap;color:#d9ceff;font:12px var(--mono)}
.beat-duration strong{font:580 31px/1 var(--display);letter-spacing:-.04em;margin-right:5px}
#beatTimeline{display:block;width:100%;height:42px;cursor:crosshair;margin:8px 0 5px;background:#111a2b;border-radius:4px;touch-action:pan-y}
.beat-foot{align-items:flex-end}.beat-foot>div:first-child{display:flex;gap:5px 12px;align-items:baseline;flex-wrap:wrap}
#beatPair{color:#e4dbff;font:600 12px var(--sans)}#beatTimes{color:#b4c3d3;font:11px var(--mono)}
.beat-controls{gap:5px}.beat-controls button{min-width:34px;min-height:28px;padding:0 5px;font:20px sans-serif}
body.focus-view .atlas,body.focus-view .sources,body.focus-view aside .sidepanel,body.focus-view #open,body.focus-view .overview{display:none}
body.focus-view .source-tools{justify-content:flex-end}
body.focus-view #wave1{height:clamp(215px,32vh,400px)}
body.focus-view .desk{grid-template-columns:minmax(0,1fr) clamp(195px,19vw,255px)}
@media(max-width:850px){.lead{justify-content:flex-end}}
@media(max-width:720px){
 .brand-inner{min-height:68px}.wordmark{gap:9px}.wordmark h1{font-size:34px}.wordmark h1 small{font-size:9px}
 .source-tools{align-items:stretch;flex-wrap:wrap;gap:6px}.source-tools .sources{flex:1;width:auto}
 .source-tools #focusView{margin-left:auto}.lead .actions{flex-wrap:wrap}.lead{margin-bottom:8px}
 body.focus-view .desk{grid-template-columns:minmax(0,1fr)}
 body.focus-view #wave1{height:clamp(165px,25vh,240px)}
 #beatPanel{padding:10px 11px}.beat-head h3{font-size:16px}.beat-head p{font-size:11px}
 .beat-duration strong{font-size:26px}#beatTimeline{height:35px}.beat-foot>div:first-child{display:grid;gap:2px}
}
.pads-view #studioWorkbench,.pads-view #linkStatus,body:not(.pads-view) #padsHome,body:not(.pads-view) #padsLink{display:none}
.pads-view{background:radial-gradient(ellipse at 0 10%,#102b32,transparent 52%),radial-gradient(ellipse at 99% 0,#1a2035,transparent 46%),#080f16}
.pads-view .brand{background:#0b161ecf;border-color:#263a44}
.pads-view .brand-inner,#padsHome{width:100%;max-width:1680px;padding-inline:clamp(14px,3.5vw,60px)}
.pads-view .brand-inner{min-height:63px}
.pads-view .wordmark{gap:11px}.pads-view .wordmark h1{font-size:clamp(25px,2.25vw,36px)}
.pads-view .wordmark h1 small{font-size:9px;letter-spacing:.18em;margin-bottom:3px}
.pads-view .mark{width:36px;height:33px;border-radius:8px;border-color:#396254}
#padsLink{font-size:11px;color:#b5cfd2}
#padsHome{margin:auto;padding-block:clamp(18px,3.2vh,38px) 26px}
.pads-head,.pads-view-actions,.pads-scope-head,.pads-clock,.pads-controls,.pads-display-controls,.pads-vital,.pads-kicker,.pads-transport,.pads-interval,.pads-take,.pads-motion,.pads-scale,#padsExpand{display:flex;align-items:center}
.pads-head,.pads-scope-head,.pads-clock,.pads-transport,.pads-interval{justify-content:space-between}
.pads-head{gap:15px;margin-bottom:clamp(13px,2.5vh,29px)}
.pads-kicker{gap:9px;color:#8cc7c2;font:600 10px/1.4 var(--mono);letter-spacing:.14em;text-transform:uppercase}
.pads-kicker i{width:15px;height:1px;background:#598d8e}
.pads-head h2{margin:6px 0 0;font:500 clamp(35px,4vw,63px)/.99 var(--display);letter-spacing:-.055em;color:#eef8f6}
.pads-view-actions{gap:8px}.pads-view-actions button{min-height:40px}
#padsTools{border-color:#344651;color:#c7d4dc}
#padsExpand{gap:9px;border-color:#456065;color:#def4ed;background:#17292e}
#padsExpand[aria-pressed=true]{background:#1c3738;border-color:#72b5a3}
.expand-icon{width:13px;height:13px;background:linear-gradient(currentColor,currentColor) top left/5px 1.5px,linear-gradient(currentColor,currentColor) top left/1.5px 5px,linear-gradient(currentColor,currentColor) top right/5px 1.5px,linear-gradient(currentColor,currentColor) top right/1.5px 5px,linear-gradient(currentColor,currentColor) bottom left/5px 1.5px,linear-gradient(currentColor,currentColor) bottom left/1.5px 5px,linear-gradient(currentColor,currentColor) bottom right/5px 1.5px,linear-gradient(currentColor,currentColor) bottom right/1.5px 5px;background-repeat:no-repeat}
.pads-monitor{display:grid;grid-template-columns:minmax(0,1fr) clamp(215px,23%,325px);border:1px solid #39505a;border-radius:15px;overflow:hidden;background:linear-gradient(130deg,#13272d,#0c1a23 75%);box-shadow:0 18px 64px #01070c55}
.pads-plot{display:flex;min-width:0;flex-direction:column;padding:clamp(12px,1.55vw,24px)}
.pads-scope-head{margin:0 1px 13px;gap:7px 12px;flex-wrap:wrap}
.pads-scope-head>div{display:flex;align-items:baseline;flex-wrap:wrap;gap:4px 12px}
.pads-scope-head h3{font:600 clamp(17px,1.55vw,24px)/1.2 var(--display);letter-spacing:-.035em;color:#ecf8f4}
#padsCoverage,.pads-clock,#padsState,.pads-scale,#padsPeakKey,.pads-take{font:500 11px/1.4 var(--mono)}
#padsCoverage{color:#9cb8c2}
#padsState{display:inline-flex;gap:7px;align-items:center;border:1px solid #37594f;border-radius:99px;padding:4px 10px;color:#a0f2ce;background:#142e29}
#padsState::before{content:"";width:6px;height:6px;border-radius:50%;background:currentColor}
#padsState[data-tone="record"]{color:#ffc4b2;border-color:#74544a;background:#342624}
#padsState[data-tone="wait"]{color:#eed097;border-color:#65573f;background:#2b2821}
#padsState[data-tone="held"]{color:#d1cbea;border-color:#544b65;background:#262336}
.pads-chart{position:relative;flex:1;min-height:clamp(260px,43vh,610px);min-height:clamp(260px,43dvh,610px);border:1px solid #315157;border-radius:8px;overflow:hidden;background:linear-gradient(168deg,#0d2026,#08191f 65%,#0a1d21)}
.pads-chart::after{content:"";position:absolute;inset:0;pointer-events:none;background:linear-gradient(#79b9a6,#79b9a6) left top/19px 1px no-repeat,linear-gradient(#79b9a6,#79b9a6) left top/1px 15px no-repeat,linear-gradient(#79b9a6,#79b9a6) right bottom/19px 1px no-repeat,linear-gradient(#79b9a6,#79b9a6) right bottom/1px 15px no-repeat}
#padsWave{position:absolute;inset:0;width:100%;height:100%;display:block}
.pads-display-controls{gap:12px;flex-wrap:wrap;margin-top:12px;color:#acc4cb}
.pads-motion{padding:3px;gap:2px;background:#08171e;border:1px solid #304952;border-radius:8px}
.pads-motion button{min-height:31px;min-width:65px;padding:4px 10px;border-radius:5px;border:1px solid transparent;background:transparent;color:#a7bec5;font-size:12px}
.pads-motion button[aria-pressed=true]{background:#203c3e;border-color:#3c6762;color:#c1f5e4}
.pads-motion button:enabled:hover,#padsExpand:enabled:hover{background:#25474a;color:#e1fff3}
.pads-scale{gap:7px;margin-left:auto}.pads-scale select{min-height:36px;padding:4px 6px;background:#10232b;border:1px solid #3b565f;border-radius:6px;color:#dceae9;font:600 12px var(--sans)}
#padsPeakKey{color:#cbbcf5;white-space:nowrap}#padsPeakKey::before{content:"";display:inline-block;margin:0 6px 1px 0;border-left:4px solid transparent;border-right:4px solid transparent;border-top:5px solid currentColor}
.pads-stats{display:grid;grid-template-rows:1.55fr 1fr .77fr;border-left:1px solid #344b54;background:#101e28}
.pads-stats>div{min-width:0;padding:clamp(14px,1.55vw,26px);border-bottom:1px solid #2a404b;display:flex;flex-flow:column;justify-content:center}
.pads-stats>div:last-child{border-bottom:0}
.pads-stats>.pads-rate-card{background:linear-gradient(126deg,#222c40,#172632 92%);box-shadow:inset 2px 0 #aea2de}
.pads-metric-label{font:600 11px/1.35 var(--mono);color:#bacdd5;letter-spacing:.07em;text-transform:uppercase}
.pads-stats small{color:#a8bcc5;font-size:12px;line-height:1.4;overflow-wrap:anywhere}
.pads-vital{gap:8px;align-items:baseline}
.pads-vital em{font:550 12px var(--mono);color:#9bbfc6}
.pads-vital strong{font:500 clamp(32px,3.25vw,54px)/1.12 var(--display);letter-spacing:-.055em;margin:3px 0;color:#c3f6e9;font-variant-numeric:tabular-nums}
.pads-rate-card .pads-vital strong{font-size:clamp(57px,5.8vw,98px);color:#e2dcff;line-height:1.04}
.pads-rate-card em{color:#c0b6e2}
.pads-interval{gap:4px 8px;flex-wrap:wrap;margin-top:13px;padding-top:9px;border-top:1px solid #3b4658;font:11px/1.3 var(--mono);color:#b4c2cb}
.pads-interval b{color:#dfd7fa;font-weight:600;white-space:nowrap}
.pads-stream-card .pads-vital strong{color:#c3deea;font-size:clamp(28px,2.9vw,44px)}
.pads-clock{grid-column:1/-1;flex-wrap:wrap;gap:4px 15px;padding:9px clamp(12px,1.6vw,25px);color:#a6c2c8;border-top:1px solid #304751;background:#0a1820}
.pads-quality{grid-column:1/-1;display:flex;align-items:baseline;flex-wrap:wrap;gap:4px 13px;padding:10px clamp(12px,1.6vw,25px);border-top:1px solid #304751;background:#112329}
.pads-quality>span{color:#aec7c9;font:550 10px var(--mono);letter-spacing:.06em;text-transform:uppercase}
.pads-quality b{color:#e7e3cd;font:650 13px var(--sans)}.pads-quality small{color:#b6cacc;font-size:12px}
.pads-filter{display:flex;align-items:center;gap:7px;font:500 11px var(--mono)}
.pads-filter select{min-height:36px;padding:4px 7px;background:#10232b;border:1px solid #3b565f;color:#dceae9;font:600 12px var(--sans)}
.pads-transport{align-items:flex-start;gap:15px;flex-wrap:wrap;padding:15px 2px 0}
.pads-controls{gap:8px 12px;flex-wrap:wrap}
.pads-controls p{color:#b2c3cc;margin:0;max-width:52ch;font-size:13px}
.pads-take{justify-content:flex-end;align-self:center;gap:5px 9px;color:#a7bbc2;flex-wrap:wrap}
.pads-take strong{color:#dde9e8;font-size:15px}.pads-take small{color:#97aab5;font:inherit;border-left:1px solid #3b4c56;padding-left:9px}
#padsRecord,.pads-board-button,#padsSave,.pads-file-record,#padsResume{display:inline-flex;align-items:center;justify-content:center;gap:9px;min-height:44px;padding:9px 18px;font:650 14px var(--sans);border-radius:8px;text-decoration:none}
#padsRecord,.pads-board-button{background:#9af4cf;color:#09251d;border:1px solid #b8ffe4}
#padsRecord::before,.pads-file-record::before{content:"";width:9px;height:9px;flex:0 0 9px;border-radius:50%;background:currentColor}
.pads-file-record{color:#dbede8;border:1px solid #405762;background:#14252d}
#padsRecord[data-stop="true"]{background:#ffc3af;color:#351f19;border-color:#ffe1d0}#padsRecord[data-stop="true"]::before{border-radius:1px}
.pads-back{margin-bottom:11px}
body.pads-maximized .brand{display:none}
#padsHome.is-expanded{max-width:none;min-height:100dvh;overflow:auto;background:#09151c;padding:clamp(14px,2.2vw,35px)}
#padsHome:fullscreen{width:100%;height:100%}
@media(min-width:761px) and (min-height:540px){
  #padsHome.is-expanded{height:100dvh;display:flex;flex-direction:column}
  #padsHome.is-expanded .pads-monitor{flex:1;grid-template-rows:minmax(0,1fr) auto auto;min-height:365px}
  #padsHome.is-expanded .pads-chart{min-height:120px}
}
@media(max-width:880px){.pads-stats>div{padding:13px}.pads-display-controls{gap:6px 8px}}
@media(max-width:760px){
  .pads-view .brand-inner{min-height:52px}#padsHome{padding-block:15px 20px}
  .pads-monitor{grid-template-columns:1fr}.pads-head{margin-bottom:13px}
  .pads-chart{min-height:clamp(218px,40dvh,400px)}
  .pads-stats{grid-template:1fr/minmax(0,1.4fr) minmax(0,1.15fr) minmax(0,.85fr);border-left:0;border-top:1px solid #344854}
  .pads-stats>div{border:0;border-left:1px solid #2b414c;padding:10px;justify-content:flex-start}
  .pads-stats>div:first-child{border-left:0}.pads-stats>.pads-rate-card{box-shadow:inset 0 2px #a298d1}
  .pads-rate-card .pads-vital strong{font-size:clamp(38px,6.7vw,51px)}.pads-vital strong,.pads-stream-card .pads-vital strong{font-size:clamp(25px,5vw,34px)}
  .pads-interval{display:grid;justify-content:start;gap:2px;margin-top:6px;padding-top:5px}
  .pads-transport{gap:8px}.pads-take{justify-content:flex-start}
}
@media(max-width:480px){
  .pads-view .brand-inner,#padsHome{padding-inline:10px}
  #padsLink{font-size:9px;gap:5px}.pads-view .wordmark h1{font-size:25px}
  .pads-head{flex-wrap:wrap;gap:10px}.pads-head h2{font-size:35px}.pads-view-actions{gap:4px}
  .pads-view-actions button{min-height:36px;padding:5px 8px;font-size:11px}#padsExpand{gap:5px}
  .pads-plot{padding:10px 8px}.pads-scope-head{gap:6px;margin-bottom:8px}
  .pads-scope-head h3{font-size:16px}.pads-scope-head>div{gap:4px 6px}
  #padsCoverage,#padsState,.pads-clock,.pads-metric-label,.pads-scale,.pads-take,#padsPeakKey{font-size:10px}
  #padsState{padding:3px 6px}.pads-display-controls{display:grid;grid-template-columns:1fr auto;gap:6px 5px;margin-top:8px}
  .pads-motion{grid-row:1;justify-self:start}.pads-motion button{min-width:49px;padding:3px 5px}.pads-scale{grid-column:2;grid-row:1;gap:4px}.pads-scale select{max-width:100px;font-size:11px}
  #padsPeakKey{grid-row:2;grid-column:1}.pads-filter{grid-row:2;grid-column:2;justify-self:end;gap:4px;font-size:10px}.pads-filter select{min-height:31px;font-size:11px}
  .pads-quality{padding:8px 9px;gap:3px 8px}.pads-quality small{width:100%;font-size:11px}.pads-metric-label{letter-spacing:0}
  .pads-stats>div{padding:9px 7px}.pads-stats small,.pads-interval{font-size:10px}
  .pads-vital{gap:4px}.pads-vital em{font-size:10px}.pads-clock{padding:7px 9px}
  .pads-controls p{font-size:12px}.pads-transport{padding-top:11px}
}
@media(max-width:360px){.pads-head h2{font-size:30px}.pads-vital{flex-wrap:wrap;gap:0 3px}.pads-chart{min-height:205px}}

  </style>
</head>
<body class="pads-view">
  <header class="brand">
    <div class="brand-inner">
      <div class="wordmark">
        <span class="mark" aria-hidden="true"><svg viewBox="0 0 26 22"><path d="M1 13h6l3-8 4 13 3-8 2 3h6" stroke="currentColor" stroke-width="2.2" fill="none" stroke-linejoin="round"/></svg></span>
        <h1><small>Pertzel Lab</small> ECG <span>Studio</span></h1>
      </div>
      <span class="link-status" id="linkStatus">Live capture off</span>
      <span class="link-status" id="padsLink">Live recorder</span>
    </div>
  </header>
  <main id="padsHome" aria-labelledby="padsHeading">
    <div class="pads-head">
      <div><span class="pads-kicker">Gravity sensor <i></i> GPIO4</span><h2 id="padsHeading">Live monitor</h2></div>
      <div class="pads-view-actions">
        <button type="button" id="padsExpand" aria-pressed="false" aria-keyshortcuts="F" title="Expand the monitor (F)"><span class="expand-icon" aria-hidden="true"></span><span id="padsExpandLabel">Full screen</span></button>
        <button type="button" class="flat" id="padsTools">Studio tools</button>
      </div>
    </div>
    <section class="pads-monitor" aria-label="Live electrode input">
      <div class="pads-plot">
        <div class="pads-scope-head"><div><h3>Electrode signal</h3><span id="padsCoverage">10 s window</span></div><span id="padsState" role="status">Waiting for board</span></div>
        <div class="pads-chart"><canvas id="padsWave" aria-label="Ten-second rolling electrode waveform in raw ADC counts"></canvas></div>
        <div class="pads-display-controls">
          <div class="pads-motion" role="group" aria-label="Trace motion">
            <button type="button" id="padsRoll" aria-pressed="true" title="Newest reading at the right edge">Rolling</button>
            <button type="button" id="padsSweep" aria-pressed="false" title="Write left to right across a ten-second sweep">Sweep</button>
          </div>
          <span id="padsPeakKey" hidden>Detected peaks</span>
          <label class="pads-scale">Scale <select id="padsScale"><option value="signal">Signal detail</option><option value="fine">Fine detail</option><option value="full">Full 0–4095</option></select></label>
          <label class="pads-filter">Line filter <select id="padsFilter" title="Filter the waveform and beat detection. The input level, signal quality and CSV use raw samples."><option value="0">Off</option><option value="50">50 Hz</option><option value="60">60 Hz</option></select></label>
        </div>
      </div>
      <aside class="pads-stats" aria-label="Live measurements">
        <div class="pads-rate-card"><span class="pads-metric-label">Estimated heart rate</span><div class="pads-vital"><strong id="padsRate">—</strong><em>BPM</em></div><small id="padsRateHint">Waiting for live samples</small>
          <div class="pads-interval"><span>Median beat interval</span><b id="padsInterval">—</b></div>
        </div>
        <div class="pads-input-card"><span class="pads-metric-label">Raw input</span><div class="pads-vital"><strong id="padsAdc">—</strong><em>ADC</em></div><small id="padsRange">Signal range —</small></div>
        <div class="pads-stream-card"><span class="pads-metric-label">Sample rate</span><div class="pads-vital"><strong id="padsCadence">—</strong><em>Hz</em></div></div>
      </aside>
      <div class="pads-quality"><span>Raw signal quality</span><b id="padsQuality">Waiting for samples</b><small id="padsAdvice"></small></div>
      <div class="pads-clock"><span id="padsTime">Device time —</span><span id="padsDelivery"></span><span id="padsGaps">Raw · ADC counts</span></div>
    </section>
    <div class="pads-transport"><div class="pads-controls">
      <button type="button" class="primary" id="padsRecord">Record</button>
      <a id="padsBoardLive" class="pads-board-button" href="http://192.168.4.1/#pads" hidden>Open live monitor</a>
      <a id="padsBoardRecord" class="pads-file-record" href="http://192.168.4.1/#record-pads" hidden>Record</a>
      <button type="button" id="padsSave" hidden>Save CSV</button>
      <button type="button" id="padsResume" class="flat" hidden>Back to live</button>
      <p id="padsNote" aria-live="polite"></p>
    </div><div class="pads-take"><span>Recorded samples</span><strong id="padsCount">0</strong><small id="padsDuration">0.0 s recorded</small></div></div>
  </main>
  <main id="studioWorkbench">
    <div class="pads-back"><button id="backToPads" type="button" class="flat">← Live pads</button></div>
    <div class="lead">
      <div class="atlas">
        <div><span>Trace navigator</span><span id="atlasSpan"></span></div>
        <canvas id="atlas" tabindex="0" role="slider" aria-label="Full trace. Select a time or use the arrow keys." aria-valuemin="0" aria-valuemax="1" aria-valuenow="0"></canvas>
      </div>
      <div class="actions">
        <button id="open">Open trace</button>
        <button class="primary" id="connect">Connect bench</button>
        <button id="previewSignal" hidden>Live preview</button>
        <button class="primary" id="quickRecord" hidden>Record via Wi-Fi</button>
      </div>
    </div>

    <div class="source-tools"><nav class="sources" aria-label="Trace sources">
      <button id="modeBench" aria-pressed="false">Bench input</button>
      <button id="modeTest" aria-pressed="false">60 BPM test</button>
      <button id="modeHuman" aria-pressed="false">Human ECG replay</button>
    </nav><button class="flat" id="focusView" type="button" aria-pressed="false" title="Toggle focus view (F)">Focus view</button></div>
    <div class="desk">
      <section class="plate" id="scope" aria-labelledby="title">
        <div class="charthead">
          <div>
            <div class="source-line"><span class="source" id="source">Recorded replay</span></div>
            <h2 id="title">BIDMC · Record 02</h2>
          </div>
          <span class="state" id="state">Paused</span>
        </div>
        <section class="telemetry" id="referenceNumbers" aria-label="Recorded signal measurements">
          <div class="metric"><div class="metric-label" id="voltageLabel">ECG · Lead II</div><div class="reading"><span id="inspect1">—</span><small>mV</small></div></div>
          <div class="metric optical"><div class="metric-label" id="secondaryLabel">Optical pulse</div><div class="reading"><span id="inspect2">—</span><small id="secondaryUnit">NU</small></div></div>
          <div class="metric neutral"><div class="metric-label">File time</div><div class="reading"><span id="fileTime">—</span><small>s</small></div></div>
        </section>
        <section class="telemetry" id="benchNumbers" aria-label="Bench sample readings" hidden>
          <div class="metric"><div class="metric-label">GPIO4 input</div><div class="reading"><span id="filmADC">—</span><small>ADC counts</small></div></div>
          <div class="metric neutral"><div class="metric-label">Samples</div><div class="reading"><span id="filmCount">0</span></div></div>
          <div class="metric neutral"><div class="metric-label">Device time</div><div class="reading"><span id="filmTime">—</span><small>s</small></div></div>
        </section>
        <div class="track">
          <div class="trackhead">
            <span class="channel"><i class="swatch"></i><span id="ch1">ECG · Lead II</span></span>
            <div class="channel-tools">
              <span class="val" id="r1"></span>
              <label id="scaleControl" hidden>Y scale <select id="adcScale"><option value="auto">Auto</option><option value="full">0–4095</option></select></label>
            </div>
          </div>
          <canvas id="wave1" tabindex="0" aria-label="First waveform. Use left and right arrows to step samples. Select a peak marker to inspect its interval."></canvas>
        </div>
        <section id="beatPanel" aria-labelledby="beatHeading" hidden>
          <div class="beat-head"><div><h3 id="beatHeading">Beat inspector</h3><p id="beatBasis"></p></div><div class="beat-duration"><strong id="beatMs">—</strong><span>ms</span></div></div>
          <canvas id="beatTimeline" tabindex="0" role="slider" aria-label="Peak intervals. Use arrow keys to select an interval." aria-valuemin="1" aria-valuemax="1" aria-valuenow="1"></canvas>
          <div class="beat-foot"><div><span id="beatPair"></span><span id="beatTimes"></span></div>
            <div class="beat-controls"><button id="beatPrev" aria-label="Previous peak interval">‹</button><button id="beatNext" aria-label="Next peak interval">›</button></div></div>
        </section>
        <div id="track2" class="track p">
          <div class="trackhead">
            <span class="channel"><i class="swatch"></i>PPG · Optical pulse</span>
            <span class="val" id="r2">Normalized units</span>
          </div>
          <canvas id="wave2" tabindex="0" aria-label="Optical pulse. Use left and right arrows to step samples."></canvas>
        </div>
        <div class="overview">
          <div class="row"><label for="seek">Time cursor</label><span class="mini" id="span"></span></div>
          <input id="seek" type="range" value="0" min="0" max="498" step="1">
        </div>
        <div class="transport">
          <div class="group"><button class="primary" id="play">Play</button><button class="flat" id="reset">Reset</button><span class="clock" id="clock"></span></div>
          <div class="group"><label for="windowSize">Window</label><select id="windowSize"><option value="4" selected>4 s</option><option value="1">1 s</option><option value="2">2 s</option><option value="8">8 s</option><option value="30">30 s</option></select></div>
        </div>
      </section>

      <aside aria-label="Trace measurements and files">
        <section class="instrument" aria-labelledby="dialTitle">
          <h3 id="dialTitle">Input level</h3>
          <div class="dial">
            <canvas id="dialFace" aria-hidden="true"></canvas>
            <div class="dial-readout"><strong id="dialValue">—</strong><span id="dialUnit">ADC counts</span></div>
          </div>
          <div class="instrument-foot">
            <div><span id="metricOneLabel">Observed range</span><b id="metricOne">—</b></div>
            <div><span id="metricTwoLabel">Heart rate</span><b id="metricTwo">Unmeasured</b></div>
          </div>
          <p id="measureBasis"></p>
        </section>
        <section class="sidepanel">
          <h3>Acquisition</h3>
          <dl class="metrics">
            <dt>Sample rate</dt><dd id="cadence">—</dd>
            <dt id="countLabel">Samples</dt><dd id="count">—</dd>
            <dt>Sample number</dt><dd id="sampleId">—</dd>
            <dt id="rangeLabel">Observed range</dt><dd id="adcRange">—</dd>
            <dt>Detected gaps</dt><dd id="gaps">—</dd>
            <dt id="railLabel">ADC rail hits</dt><dd id="rails">—</dd>
          </dl>
          <div class="adc-meter" id="adcMeter" hidden title="Observed input range and selected sample on the full ADC scale">
            <div class="meter-track" aria-hidden="true"><i id="adcEnvelope"></i><i id="adcTick"></i></div>
            <div class="endpoints"><span>0</span><span>4,095 counts</span></div>
          </div>
        </section>
        <section class="sidepanel">
          <div class="insptitle"><h3>Time calipers</h3><span id="delta">—</span></div>
          <p id="markTimes" class="summary">Place A and B at two samples to measure their time apart.</p>
          <div class="group tools"><button id="markA" class="flat">Set A</button><button id="markB" class="flat">Set B</button><button id="clearMarks" class="flat" hidden>Clear</button></div>
        </section>
        <section class="sidepanel source-panel">
          <h3>Trace source</h3>
          <p id="explanation" class="summary"></p>
          <p id="details" class="summary"></p>
          <div class="group tools"><button id="save" class="flat">Save clip</button><button id="export">Export CSV</button></div>
        </section>
      </aside>
    </div>
    <div role="status" aria-live="polite" class="notice" id="notice"></div>
    <footer class="provenance" id="credit" hidden>Reference recording from Pimentel et al., PhysioNet BIDMC v1.0.0, record 02. Inter-channel timing is unverified. <a href="https://physionet.org/content/bidmc/1.0.0/" target="_blank" rel="noopener">Dataset and credit</a> · <a href="https://opendatacommons.org/licenses/by/1-0/" target="_blank" rel="noopener">ODC-By 1.0</a></footer>
  </main>

  <dialog id="choices" aria-labelledby="openTitle">
    <h2 id="openTitle">Open a trace</h2>
    <p>Open a Studio CSV or clip, a BIDMC signal CSV, or one of the recordings below.</p>
    <div class="actions"><button id="chooseFile" class="primary">Choose file</button><button id="savedBench" hidden>Saved bench run</button><button id="example">PhysioNet BIDMC 02</button></div>
    <div class="close-row"><button class="close flat">Close</button></div>
  </dialog>
  <input type="file" id="file" accept=".csv,.json,text/csv,application/json">
  <dialog id="device" aria-labelledby="connectTitle">
    <h2 id="connectTitle">Connect the bench</h2>
    <p>Use the unverified-input setting for an empty electrode jack. Select simulator only when a physical ECG simulator supplies the signal.</p>
    <label for="inputKind">Input on the bench</label>
    <select id="inputKind"><option value="Bench electrical input">DC or unverified input</option><option value="ECG simulator">ECG simulator connected</option></select>
    <p>For USB, use desktop Chrome or Edge with Serial Monitor closed. For Wi-Fi, open Studio from the board’s own address.</p>
    <div class="actions"><button id="usb" class="primary">Use USB</button><button id="wifi">Use board Wi-Fi</button><button class="close flat">Close</button></div>
  </dialog>
  <dialog id="signalDialog" aria-labelledby="signalTitle">
    <div class="signal-heading"><div><span class="signal-origin" id="previewOrigin"></span><h2 id="signalTitle">Signal preview</h2></div><button type="button" id="previewClose" class="flat">Close</button></div>
    <div class="signal-state"><strong id="previewState" role="status"></strong><span id="previewClock"></span></div>
    <section class="signal-scope" aria-label="Two-second signal window">
      <div class="signal-trackhead"><span id="previewUnit">ADC counts</span>
        <div role="group" aria-label="Displayed signal"><button id="previewRaw" aria-pressed="true">Raw</button><button id="previewTrend" aria-pressed="false">Detrended</button></div>
      </div>
      <canvas id="previewWave" aria-label="Recent signal in ADC counts"></canvas>
      <div class="signal-axis"><span id="previewAxis"></span><span id="previewSpan"></span></div>
    </section>
    <dl class="signal-metrics">
      <div><dt>Raw range</dt><dd id="previewRange">—</dd><small>ADC counts</small></div>
      <div><dt>ADC limit hits</dt><dd id="previewRails">—</dd><small>0 or 4,095</small></div>
      <div><dt>Baseline slope</dt><dd id="previewSlope">—</dd><small>counts/s</small></div>
      <div><dt>50 Hz component</dt><dd id="preview50">—</dd><small>peak counts</small></div>
      <div><dt>60 Hz component</dt><dd id="preview60">—</dd><small>peak counts</small></div>
      <div><dt>Sample rate</dt><dd id="previewRate">—</dd><small>Hz</small></div>
    </dl>
    <div class="signal-actions"><span id="previewHistory"></span><button type="button" id="previewRecord" class="primary">Record via Wi-Fi</button></div>
  </dialog>
  <script id="reference" type="text/plain">0,0.14453,0.63636
0.008,0.15625,0.65689
0.016,0.15625,0.67351
0.024,0.16016,0.68817
0.032,0.16016,0.6999
0.04,0.19531,0.7087
0.048,0.31445,0.71652
0.056,0.42969,0.72043
0.064,0.50586,0.72336
0.072,0.41016,0.72434
0.08,0.080078,0.72532
0.088,0.025391,0.72434
0.096,0.13086,0.72239
0.104,0.15625,0.71848
0.112,0.17578,0.71359
0.12,0.17969,0.70674
0.128,0.18555,0.69892
0.136,0.18945,0.68915
0.144,0.20117,0.67742
0.152,0.20508,0.66471
0.16,0.20508,0.652
0.168,0.21094,0.63636
0.176,0.2207,0.62072
0.184,0.2207,0.60411
0.192,0.23047,0.58749
0.2,0.23438,0.57185
0.208,0.24609,0.55718
0.216,0.25586,0.54448
0.224,0.25977,0.53372
0.232,0.26562,0.52395
0.24,0.26562,0.51515
0.248,0.27539,0.50635
0.256,0.27539,0.50049
0.264,0.27539,0.49365
0.272,0.2793,0.48778
0.28,0.2793,0.48094
0.288,0.26562,0.4741
0.296,0.24609,0.46725
0.304,0.22461,0.46139
0.312,0.20508,0.45455
0.32,0.17969,0.4477
0.328,0.16602,0.44184
0.336,0.15625,0.43597
0.344,0.15039,0.43109
0.352,0.15625,0.4262
0.36,0.16992,0.42229
0.368,0.17969,0.4174
0.376,0.18945,0.41251
0.384,0.19531,0.40762
0.392,0.20117,0.40274
0.4,0.20117,0.39785
0.408,0.20508,0.39296
0.416,0.21094,0.38905
0.424,0.21484,0.38514
0.432,0.21484,0.38123
0.44,0.2207,0.37732
0.448,0.21484,0.37439
0.456,0.21484,0.37146
0.464,0.21094,0.36852
0.472,0.21484,0.36461
0.48,0.2207,0.3607
0.488,0.25,0.35679
0.496,0.27539,0.35288
0.504,0.28516,0.34897
0.512,0.29492,0.34409
0.52,0.33594,0.34115
0.528,0.35938,0.33822
0.536,0.34961,0.33822
0.544,0.33008,0.34018
0.552,0.29102,0.34604
0.56,0.26562,0.35582
0.568,0.27539,0.37243
0.576,0.25586,0.39492
0.584,0.20508,0.42229
0.592,0.16992,0.45552
0.6,0.15625,0.48974
0.608,0.15039,0.52493
0.616,0.14062,0.55816
0.624,0.14453,0.58847
0.632,0.13477,0.61584
0.64,0.14062,0.63832
0.648,0.14453,0.65494
0.656,0.14453,0.66764
0.664,0.14453,0.68035
0.672,0.15039,0.69013
0.68,0.17578,0.69795
0.688,0.28516,0.70479
0.696,0.41602,0.7087
0.704,0.49414,0.71163
0.712,0.50586,0.71261
0.72,0.095703,0.71261
0.728,0.019531,0.71163
0.736,0.11523,0.7087
0.744,0.13477,0.70479
0.752,0.16016,0.6999
0.76,0.16602,0.69306
0.768,0.16992,0.68524
0.776,0.18555,0.67546
0.784,0.18555,0.66373
0.792,0.18945,0.65005
0.8,0.19531,0.63539
0.808,0.20508,0.61877
0.816,0.20508,0.60313
0.824,0.21484,0.58651
0.832,0.21484,0.57087
0.84,0.23047,0.55523
0.848,0.23047,0.54252
0.856,0.23438,0.53177
0.864,0.25,0.52004
0.872,0.25586,0.51026
0.88,0.25586,0.50049
0.888,0.25977,0.49169
0.896,0.26953,0.48387
0.904,0.27539,0.47703
0.912,0.27539,0.47019
0.92,0.26953,0.46334
0.928,0.25586,0.45748
0.936,0.24609,0.45161
0.944,0.23047,0.44575
0.952,0.20117,0.44086
0.96,0.17578,0.43695
0.968,0.16016,0.43206
0.976,0.15039,0.4262
0.984,0.15039,0.42131
0.992,0.16016,0.4174
1,0.17578,0.41349
1.008,0.18945,0.40958
1.016,0.19531,0.40469
1.024,0.20508,0.40078
1.032,0.20117,0.39589
1.04,0.20508,0.39198
1.048,0.21094,0.38807
1.056,0.21094,0.38612
1.064,0.21484,0.38221
1.072,0.21484,0.3783
1.08,0.21484,0.37439
1.088,0.2207,0.36364
1.096,0.22461,0.34995
1.104,0.2207,0.34115
1.112,0.22461,0.33529
1.12,0.2207,0.3304
1.128,0.25,0.32649
1.136,0.2793,0.32258
1.144,0.29102,0.31769
1.152,0.28516,0.31476
1.16,0.3457,0.31281
1.168,0.35938,0.30987
1.176,0.37109,0.30792
1.184,0.33594,0.3089
1.192,0.29492,0.31378
1.2,0.26953,0.32454
1.208,0.2793,0.34213
1.216,0.25,0.36755
1.224,0.20117,0.39785
1.232,0.16602,0.43402
1.24,0.16016,0.47312
1.248,0.14453,0.50635
1.256,0.14453,0.53763
1.264,0.14062,0.56989
1.272,0.14453,0.6002
1.28,0.14453,0.62659
1.288,0.15039,0.64907
1.296,0.15625,0.66764
1.304,0.15039,0.68328
1.312,0.16016,0.69599
1.32,0.17578,0.70577
1.328,0.29102,0.71359
1.336,0.41992,0.71848
1.344,0.51953,0.72239
1.352,0.43945,0.72434
1.36,0.095703,0.72336
1.368,0.041016,0.72141
1.376,0.14062,0.71848
1.384,0.14453,0.71457
1.392,0.17578,0.7087
1.4,0.16992,0.70088
1.408,0.16602,0.6911
1.416,0.16602,0.67937
1.424,0.17969,0.66667
1.432,0.18555,0.65103
1.44,0.19531,0.63441
1.448,0.19531,0.61877
1.456,0.20117,0.60313
1.464,0.20508,0.58651
1.472,0.21094,0.56989
1.48,0.21484,0.55327
1.488,0.2207,0.53763
1.496,0.22461,0.52297
1.504,0.23047,0.51026
1.512,0.23438,0.49951
1.52,0.24023,0.48974
1.528,0.25,0.47996
1.536,0.25586,0.47214
1.544,0.25977,0.4653
1.552,0.25586,0.45846
1.56,0.25977,0.45259
1.568,0.24023,0.44673
1.576,0.23047,0.43988
1.584,0.21094,0.43304
1.592,0.19531,0.4262
1.6,0.16602,0.42033
1.608,0.15039,0.41349
1.616,0.14453,0.40762
1.624,0.14453,0.40176
1.632,0.15625,0.39589
1.64,0.17969,0.39003
1.648,0.18555,0.38612
1.656,0.19531,0.38221
1.664,0.20117,0.37634
1.672,0.20117,0.37146
1.68,0.20508,0.36657
1.688,0.20508,0.3607
1.696,0.20508,0.35582
1.704,0.20508,0.35191
1.712,0.21094,0.34702
1.72,0.21094,0.34213
1.728,0.21484,0.33724
1.736,0.21484,0.33431
1.744,0.21484,0.3304
1.752,0.22461,0.32747
1.76,0.23047,0.32454
1.768,0.25586,0.32063
1.776,0.29102,0.31574
1.784,0.29102,0.31085
1.792,0.31055,0.30596
1.8,0.34961,0.30108
1.808,0.375,0.29717
1.816,0.35938,0.29619
1.824,0.33984,0.29814
1.832,0.30078,0.30401
1.84,0.28516,0.31476
1.848,0.30078,0.32942
1.856,0.26562,0.34897
1.864,0.21094,0.37439
1.872,0.18555,0.40665
1.88,0.17969,0.44184
1.888,0.17578,0.47801
1.896,0.16016,0.5132
1.904,0.16016,0.54545
1.912,0.16992,0.57478
1.92,0.16602,0.6002
1.928,0.16016,0.6217
1.936,0.16602,0.63832
1.944,0.16992,0.65103
1.952,0.17578,0.65885
1.96,0.21094,0.66373
1.968,0.32031,0.66862
1.976,0.45508,0.67351
1.984,0.58984,0.67742
1.992,0.5,0.68133
2,0.15625,0.68719
2.008,0.12109,0.69501
2.016,0.20117,0.70283
2.024,0.18555,0.71261
2.032,0.18945,0.72043
2.04,0.18945,0.7263
2.048,0.18555,0.72923
2.056,0.18945,0.72825
2.064,0.19531,0.72532
2.072,0.20117,0.7175
2.08,0.20508,0.70674
2.088,0.20508,0.69208
2.096,0.21094,0.67351
2.104,0.21484,0.65298
2.112,0.2207,0.62952
2.12,0.23047,0.60508
2.128,0.24609,0.58162
2.136,0.23438,0.55816
2.144,0.24023,0.53763
2.152,0.25,0.52004
2.16,0.25586,0.50635
2.168,0.25586,0.49267
2.176,0.25977,0.47996
2.184,0.26562,0.46823
2.192,0.25586,0.45552
2.2,0.25586,0.44477
2.208,0.24609,0.43402
2.216,0.22461,0.42424
2.224,0.20117,0.41447
2.232,0.17578,0.40469
2.24,0.16016,0.39687
2.248,0.14062,0.39003
2.256,0.14453,0.38416
2.264,0.14453,0.3783
2.272,0.16016,0.37243
2.28,0.17969,0.36755
2.288,0.18945,0.36461
2.296,0.20117,0.36168
2.304,0.21094,0.35875
2.312,0.22461,0.35484
2.32,0.23047,0.35093
2.328,0.23047,0.34702
2.336,0.23047,0.34115
2.344,0.23438,0.33529
2.352,0.23047,0.3304
2.36,0.23438,0.32551
2.368,0.23438,0.31867
2.376,0.23438,0.31085
2.384,0.23438,0.30303
2.392,0.24023,0.29521
2.4,0.24609,0.28739
2.408,0.26953,0.27859
2.416,0.30078,0.26979
2.424,0.30078,0.261
2.432,0.31445,0.2522
2.44,0.35547,0.2434
2.448,0.38086,0.23754
2.456,0.36523,0.23363
2.464,0.33984,0.23069
2.472,0.30078,0.23069
2.48,0.2793,0.23558
2.488,0.29492,0.24536
2.496,0.26562,0.26197
2.504,0.22461,0.28543
2.512,0.18555,0.31281
2.52,0.17969,0.34213
2.528,0.17578,0.37341
2.536,0.16992,0.40371
2.544,0.16602,0.42815
2.552,0.16016,0.44868
2.56,0.16602,0.46921
2.568,0.16602,0.4868
2.576,0.16992,0.50147
2.584,0.16602,0.51417
2.592,0.17578,0.52395
2.6,0.20508,0.53079
2.608,0.32422,0.53666
2.616,0.46484,0.54057
2.624,0.58984,0.54252
2.632,0.4707,0.5435
2.64,0.11523,0.5435
2.648,0.085938,0.54154
2.656,0.17969,0.53959
2.664,0.17578,0.53568
2.672,0.18945,0.52981
2.68,0.18555,0.52395
2.688,0.18945,0.51613
2.696,0.19531,0.50635
2.704,0.20508,0.49462
2.712,0.21094,0.48192
2.72,0.21094,0.46725
2.728,0.22461,0.45259
2.736,0.23047,0.43695
2.744,0.23047,0.42326
2.752,0.23438,0.41251
2.76,0.24609,0.3998
2.768,0.25,0.3871
2.776,0.25977,0.37537
2.784,0.26562,0.36461
2.792,0.27539,0.35582
2.8,0.27539,0.348
2.808,0.27539,0.34115
2.816,0.27539,0.33627
2.824,0.28516,0.33236
2.832,0.28516,0.32845
2.84,0.2793,0.32551
2.848,0.26562,0.32258
2.856,0.25586,0.32063
2.864,0.23438,0.31769
2.872,0.21094,0.31378
2.88,0.18945,0.3089
2.888,0.17969,0.30499
2.896,0.16992,0.30108
2.904,0.17578,0.29814
2.912,0.18555,0.29619
2.92,0.20508,0.29326
2.928,0.21484,0.29032
2.936,0.22461,0.28739
2.944,0.23047,0.28641
2.952,0.23047,0.28446
2.96,0.23438,0.2825
2.968,0.23438,0.27957
2.976,0.23438,0.27761
2.984,0.23438,0.27468
2.992,0.23438,0.27273
3,0.23438,0.27077
3.008,0.24609,0.26882
3.016,0.24609,0.26588
3.024,0.25,0.26295
3.032,0.25,0.261
3.04,0.25586,0.25806
3.048,0.26953,0.25709
3.056,0.31055,0.25513
3.064,0.32031,0.25318
3.072,0.33008,0.25122
3.08,0.35938,0.24829
3.088,0.39453,0.24731
3.096,0.40039,0.24633
3.104,0.37109,0.24829
3.112,0.33984,0.25513
3.12,0.30078,0.26686
3.128,0.31055,0.28641
3.136,0.29492,0.31672
3.144,0.24609,0.35093
3.152,0.20508,0.38319
3.16,0.18555,0.41935
3.168,0.17969,0.45552
3.176,0.16992,0.49169
3.184,0.16602,0.52493
3.192,0.16992,0.55425
3.2,0.16992,0.58065
3.208,0.17578,0.60215
3.216,0.16992,0.61975
3.224,0.17969,0.63441
3.232,0.17969,0.64712
3.24,0.20117,0.65689
3.248,0.2793,0.66373
3.256,0.41992,0.66764
3.264,0.49414,0.67058
3.272,0.53516,0.67351
3.28,0.22461,0.67449
3.288,0.050781,0.67449
3.296,0.13477,0.67351
3.304,0.16016,0.67058
3.312,0.18555,0.66667
3.32,0.19531,0.66178
3.328,0.20117,0.65396
3.336,0.20508,0.64516
3.344,0.21094,0.63539
3.352,0.21484,0.62463
3.36,0.2207,0.61193
3.368,0.23047,0.59726
3.376,0.23047,0.5826
3.384,0.23438,0.56696
3.392,0.24023,0.5523
3.4,0.24609,0.53763
3.408,0.25586,0.52395
3.416,0.25977,0.51222
3.424,0.26562,0.50147
3.432,0.26562,0.49169
3.44,0.27539,0.48289
3.448,0.27539,0.47605
3.456,0.28516,0.47116
3.464,0.29102,0.4653
3.472,0.29492,0.45943
3.48,0.28516,0.45455
3.488,0.27539,0.44966
3.496,0.25977,0.44477
3.504,0.24023,0.43988
3.512,0.22461,0.435
3.52,0.20508,0.43011
3.528,0.17969,0.42522
3.536,0.17578,0.42033
3.544,0.17578,0.41642
3.552,0.17969,0.41349
3.56,0.18945,0.40958
3.568,0.20508,0.40567
3.576,0.21484,0.40176
3.584,0.2207,0.39785
3.592,0.22461,0.39296
3.6,0.23047,0.38905
3.608,0.23047,0.38514
3.616,0.22461,0.38221
3.624,0.22461,0.3783
3.632,0.23047,0.37439
3.64,0.23047,0.37146
3.648,0.23047,0.36852
3.656,0.23047,0.36657
3.664,0.23047,0.36461
3.672,0.23438,0.36168
3.68,0.23438,0.35777
3.688,0.25,0.35484
3.696,0.28516,0.35191
3.704,0.30469,0.348
3.712,0.31055,0.34506
3.72,0.33984,0.34213
3.728,0.375,0.34018
3.736,0.38477,0.34018
3.744,0.35938,0.34213
3.752,0.33594,0.34702
3.76,0.28516,0.35582
3.768,0.27539,0.3695
3.776,0.29492,0.39003
3.784,0.24609,0.41642
3.792,0.20117,0.44868
3.8,0.17969,0.48387
3.808,0.16992,0.52004
3.816,0.16016,0.55621
3.824,0.16016,0.59042
3.832,0.15625,0.62072
3.84,0.16016,0.64809
3.848,0.15625,0.66862
3.856,0.16016,0.68328
3.864,0.16602,0.69795
3.872,0.16992,0.71065
3.88,0.17578,0.72239
3.888,0.22461,0.73118
3.896,0.36523,0.73803
3.904,0.45508,0.74291
3.912,0.51953,0.74682
3.92,0.32422,0.74878
3.928,0.041016,0.74976
3.936,0.099609,0.74878
3.944,0.14453,0.74585
3.952,0.17578,0.74096
3.96,0.19531,0.73607
3.968,0.18945,0.73021
3.976,0.20508,0.72141
3.984,0.21094,0.71163
3.992,0.21484,0.6999
4,0.2207,0.68622
4.008,0.22461,0.67058
4.016,0.2207,0.65494
4.024,0.2207,0.63832
4.032,0.22461,0.6217
4.04,0.24023,0.60606
4.048,0.24023,0.59238
4.056,0.25,0.57967
4.064,0.25,0.56696
4.072,0.25586,0.55523
4.08,0.25977,0.54448
4.088,0.26953,0.5347
4.096,0.27539,0.52688
4.104,0.27539,0.51906
4.112,0.27539,0.51222
4.12,0.27539,0.50635
4.128,0.26953,0.49951
4.136,0.25586,0.49365
4.144,0.24023,0.48778
4.152,0.22461,0.48289
4.16,0.20508,0.47801
4.168,0.17969,0.47214
4.176,0.16602,0.46628
4.184,0.16016,0.45943
4.192,0.16992,0.45259
4.2,0.17578,0.44575
4.208,0.18945,0.43988
4.216,0.19531,0.43402
4.224,0.20508,0.42913
4.232,0.21484,0.42522
4.24,0.2207,0.42131
4.248,0.2207,0.41838
4.256,0.2207,0.41447
4.264,0.21484,0.41056
4.272,0.22461,0.40665
4.28,0.22461,0.40176
4.288,0.23047,0.39687
4.296,0.23047,0.39198
4.304,0.23047,0.38807
4.312,0.23047,0.38416
4.32,0.23047,0.38123
4.328,0.23047,0.37732
4.336,0.24023,0.37341
4.344,0.2793,0.37048
4.352,0.30078,0.36755
4.36,0.30469,0.36461
4.368,0.33008,0.3607
4.376,0.36523,0.35777
4.384,0.38086,0.35582
4.392,0.35938,0.35679
4.4,0.33008,0.36364
4.408,0.2793,0.37439
4.416,0.27539,0.39198
4.424,0.29492,0.41544
4.432,0.24609,0.44379
4.44,0.20508,0.47214
4.448,0.17969,0.50049
4.456,0.16602,0.53177
4.464,0.15625,0.565
4.472,0.15625,0.59531
4.48,0.14453,0.62366
4.488,0.15625,0.64809
4.496,0.16016,0.66862
4.504,0.15625,0.68622
4.512,0.16016,0.6999
4.52,0.16016,0.71065
4.528,0.16602,0.71848
4.536,0.21484,0.72434
4.544,0.34961,0.72825
4.552,0.44922,0.73021
4.56,0.50977,0.73118
4.568,0.33008,0.73216
4.576,0.03125,0.73216
4.584,0.089844,0.73021
4.592,0.14453,0.7263
4.6,0.16992,0.72141
4.608,0.18555,0.71457
4.616,0.18555,0.70479
4.624,0.18945,0.69501
4.632,0.18945,0.68231
4.64,0.20508,0.6696
4.648,0.20508,0.65689
4.656,0.21484,0.64125
4.664,0.2207,0.62561
4.672,0.22461,0.60899
4.68,0.23047,0.59335
4.688,0.23047,0.57771
4.696,0.24023,0.56403
4.704,0.25586,0.55034
4.712,0.25586,0.53861
4.72,0.25586,0.52786
4.728,0.26562,0.51808
4.736,0.26562,0.51026
4.744,0.27539,0.5044
4.752,0.27539,0.49853
4.76,0.2793,0.49267
4.768,0.28516,0.4868
4.776,0.27539,0.48094
4.784,0.26562,0.47507
4.792,0.24609,0.46823
4.8,0.23047,0.46139
4.808,0.20508,0.4565
4.816,0.17969,0.45161
4.824,0.16602,0.44673
4.832,0.16016,0.44184
4.84,0.16016,0.43793
4.848,0.17578,0.43402
4.856,0.19531,0.43011
4.864,0.20508,0.42424
4.872,0.21484,0.41935
4.88,0.2207,0.41544
4.888,0.2207,0.41056
4.896,0.21094,0.40665
4.904,0.2207,0.40274
4.912,0.22461,0.39785
4.92,0.22461,0.39394
4.928,0.22461,0.39003
4.936,0.23047,0.38514
4.944,0.23438,0.38221
4.952,0.23047,0.37928
4.96,0.23047,0.37537
4.968,0.23047,0.37146
4.976,0.23438,0.36755
4.984,0.23047,0.36364
4.992,0.26562,0.35973
5,0.29102,0.35582
5.008,0.29492,0.35288
5.016,0.31445,0.34995
5.024,0.35547,0.348
5.032,0.37109,0.348
5.04,0.35938,0.34897
5.048,0.33984,0.35386
5.056,0.29492,0.36364
5.064,0.27539,0.37928
5.072,0.29492,0.40176
5.08,0.25977,0.43011
5.088,0.21484,0.46334
5.096,0.17969,0.49951
5.104,0.17969,0.53666
5.112,0.16602,0.57087
5.12,0.16992,0.60313
5.128,0.16602,0.63148
5.136,0.16602,0.65494
5.144,0.16016,0.67253
5.152,0.16016,0.68524
5.16,0.16016,0.69697
5.168,0.16992,0.70674
5.176,0.16602,0.71554
5.184,0.19531,0.72043
5.192,0.32031,0.72434
5.2,0.43945,0.7263
5.208,0.55078,0.72825
5.216,0.42969,0.72825
5.224,0.095703,0.72727
5.232,0.064453,0.72434
5.24,0.16992,0.71945
5.248,0.16016,0.71261
5.256,0.17969,0.70479
5.264,0.17969,0.69404
5.272,0.18555,0.68133
5.28,0.18555,0.66667
5.288,0.18945,0.65005
5.296,0.19531,0.63148
5.304,0.19531,0.6129
5.312,0.19531,0.59238
5.32,0.20508,0.57185
5.328,0.21484,0.5523
5.336,0.21484,0.53372
5.344,0.2207,0.51808
5.352,0.23047,0.50538
5.36,0.23438,0.49169
5.368,0.23438,0.47898
5.376,0.24023,0.46823
5.384,0.24609,0.45748
5.392,0.25,0.44673
5.4,0.25586,0.43695
5.408,0.26953,0.42717
5.416,0.25586,0.41838
5.424,0.25586,0.40958
5.432,0.24609,0.40176
5.44,0.23438,0.39492
5.448,0.21094,0.38905
5.456,0.18945,0.38221
5.464,0.16602,0.37634
5.472,0.16016,0.3695
5.48,0.14453,0.36266
5.488,0.15625,0.35484
5.496,0.16602,0.34897
5.504,0.17969,0.34213
5.512,0.20117,0.33627
5.52,0.20508,0.32942
5.528,0.21094,0.32356
5.536,0.22461,0.31672
5.544,0.2207,0.31183
5.552,0.22461,0.30792
5.56,0.23047,0.30303
5.568,0.2207,0.29814
5.576,0.23047,0.29326
5.584,0.23047,0.28739
5.592,0.23047,0.28152
5.6,0.22461,0.27566
5.608,0.23047,0.27077
5.616,0.23047,0.26588
5.624,0.23047,0.261
5.632,0.24023,0.25611
5.64,0.26562,0.25318
5.648,0.29492,0.24927
5.656,0.30078,0.24536
5.664,0.31055,0.24047
5.672,0.34961,0.23558
5.68,0.375,0.23265
5.688,0.38086,0.23265
5.696,0.34961,0.23656
5.704,0.30469,0.24633
5.712,0.29102,0.26197
5.72,0.30078,0.28641
5.728,0.26953,0.31867
5.736,0.23047,0.35582
5.744,0.18555,0.39101
5.752,0.17969,0.42522
5.76,0.17578,0.46334
5.768,0.16992,0.50244
5.776,0.16602,0.53861
5.784,0.16016,0.56989
5.792,0.15625,0.59726
5.8,0.15039,0.61975
5.808,0.16016,0.63734
5.816,0.16602,0.652
5.824,0.16602,0.66276
5.832,0.18945,0.67058
5.84,0.31445,0.67546
5.848,0.44531,0.67742
5.856,0.58984,0.67937
5.864,0.50977,0.67937
5.872,0.15625,0.67742
5.88,0.10547,0.67449
5.888,0.19531,0.6696
5.896,0.16992,0.66276
5.904,0.18555,0.65396
5.912,0.17969,0.64321
5.92,0.18555,0.6305
5.928,0.17969,0.61486
5.936,0.17969,0.59726
5.944,0.18945,0.57967
5.952,0.18555,0.56305
5.96,0.19531,0.54448
5.968,0.20117,0.52395
5.976,0.20508,0.50538
5.984,0.21094,0.48583
5.992,0.21484,0.46921
6,0.22461,0.45259
6.008,0.23047,0.43793
6.016,0.23047,0.42424
6.024,0.24609,0.41349
6.032,0.24609,0.40274
6.04,0.25586,0.39492
6.048,0.25586,0.38807
6.056,0.25586,0.38123
6.064,0.25586,0.37341
6.072,0.25,0.36657
6.08,0.23047,0.35875
6.088,0.2207,0.35093
6.096,0.18945,0.34311
6.104,0.17969,0.33627
6.112,0.15625,0.32942
6.12,0.13477,0.32356
6.128,0.13086,0.31672
6.136,0.13477,0.31183
6.144,0.15039,0.30694
6.152,0.16016,0.30205
6.16,0.17578,0.29619
6.168,0.18945,0.29032
6.176,0.21094,0.28446
6.184,0.21484,0.27957
6.192,0.2207,0.27468
6.2,0.2207,0.26979
6.208,0.22461,0.26393
6.216,0.2207,0.25806
6.224,0.23047,0.2522
6.232,0.23047,0.24633
6.24,0.23438,0.24145
6.248,0.23438,0.23754
6.256,0.24609,0.23363
6.264,0.24609,0.22972
6.272,0.24609,0.22581
6.28,0.24609,0.2219
6.288,0.25586,0.21799
6.296,0.28516,0.2131
6.304,0.31055,0.20821
6.312,0.31055,0.20332
6.32,0.33984,0.19941
6.328,0.375,0.1955
6.336,0.39062,0.1955
6.344,0.36523,0.19844
6.352,0.33984,0.20821
6.36,0.29492,0.22385
6.368,0.29102,0.24829
6.376,0.30469,0.27957
6.384,0.25977,0.31769
6.392,0.21484,0.3607
6.4,0.19531,0.40469
6.408,0.18555,0.44966
6.416,0.17969,0.49169
6.424,0.17578,0.52884
6.432,0.16602,0.56207
6.44,0.16602,0.58651
6.448,0.16602,0.60508
6.456,0.17578,0.62268
6.464,0.16602,0.63734
6.472,0.16992,0.64907
6.48,0.17578,0.65885
6.488,0.25586,0.66667
6.496,0.38477,0.67253
6.504,0.48047,0.67644
6.512,0.5293,0.6784
6.52,0.30078,0.6784
6.528,0.041016,0.67742
6.536,0.12109,0.67449
6.544,0.15625,0.6696
6.552,0.17578,0.66276
6.56,0.18945,0.65396
6.568,0.19531,0.64321
6.576,0.20508,0.62854
6.584,0.20508,0.6129
6.592,0.20508,0.59433
6.6,0.21484,0.5738
6.608,0.22461,0.55327
6.616,0.23047,0.53275
6.624,0.23047,0.51222
6.632,0.23047,0.49267
6.64,0.24023,0.47605
6.648,0.24609,0.46139
6.656,0.25586,0.44673
6.664,0.26562,0.43304
6.672,0.27539,0.42033
6.68,0.27539,0.4086
6.688,0.27539,0.39785
6.696,0.27539,0.38807
6.704,0.28516,0.37928
6.712,0.29102,0.37146
6.72,0.29102,0.36364
6.728,0.27539,0.35679
6.736,0.26953,0.34995
6.744,0.25586,0.34506
6.752,0.23438,0.3392
6.76,0.21484,0.33236
6.768,0.18555,0.32454
6.776,0.16992,0.31769
6.784,0.16992,0.31085
6.792,0.17578,0.30401
6.8,0.17969,0.29912
6.808,0.19531,0.29326
6.816,0.20508,0.28837
6.824,0.2207,0.28348
6.832,0.22461,0.27859
6.84,0.23047,0.27468
6.848,0.23047,0.27077
6.856,0.23047,0.26686
6.864,0.23047,0.26295
6.872,0.23438,0.25904
6.88,0.23047,0.25513
6.888,0.23438,0.25122
6.896,0.23438,0.24829
6.904,0.24023,0.24438
6.912,0.23438,0.24047
6.92,0.24023,0.23656
6.928,0.24609,0.23363
6.936,0.24023,0.23167
6.944,0.26562,0.22972
6.952,0.30078,0.22678
6.96,0.31445,0.22287
6.968,0.31055,0.21994
6.976,0.35547,0.21799
6.984,0.38086,0.21701
6.992,0.39062,0.22092
7,0.36523,0.22972
7.008,0.33008,0.24536
7.016,0.28516,0.26882
7.024,0.30469,0.3001
7.032,0.2793,0.3392
7.04,0.23438,0.37732
7.048,0.20117,0.41544
7.056,0.17969,0.45943
7.064,0.16602,0.50342
7.072,0.16602,0.54643
7.08,0.16016,0.58553
7.088,0.16016,0.61975
7.096,0.16016,0.64907
7.104,0.16016,0.67253
7.112,0.16016,0.69306
7.12,0.16016,0.7087
7.128,0.16602,0.72141
7.136,0.18555,0.73021
7.144,0.2793,0.73509
7.152,0.41992,0.73998
7.16,0.49414,0.74389
7.168,0.5293,0.7478
7.176,0.16602,0.74976
7.184,0.044922,0.75073
7.192,0.13477,0.74878
7.2,0.16016,0.74487
7.208,0.18945,0.73803
7.216,0.20117,0.72923
7.224,0.20117,0.71652
7.232,0.20117,0.70283
7.24,0.20508,0.68915
7.248,0.21094,0.67546
7.256,0.22461,0.65885
7.264,0.2207,0.64125
7.272,0.23047,0.62268
7.28,0.23047,0.60508
7.288,0.24609,0.58847
7.296,0.25,0.57185
7.304,0.25586,0.55621
7.312,0.25586,0.54154
7.32,0.26562,0.52884
7.328,0.26953,0.51613
7.336,0.27539,0.50538
7.344,0.2793,0.4956
7.352,0.28516,0.48778
7.36,0.29102,0.47996
7.368,0.2793,0.47507
7.376,0.29102,0.47214
7.384,0.27539,0.47312
7.392,0.25977,0.47801
7.4,0.24609,0.48485
7.408,0.22461,0.49462
7.416,0.20117,0.50538
7.424,0.17969,0.51613
7.432,0.16602,0.5259
7.44,0.16602,0.53372
7.448,0.17578,0.54057
7.456,0.18555,0.54839
7.464,0.19531,0.55621
7.472,0.21094,0.565
7.48,0.21484,0.57283
7.488,0.2207,0.57869
7.496,0.2207,0.58162
7.504,0.22461,0.57869
7.512,0.22461,0.57087
7.52,0.23047,0.55718
7.528,0.23047,0.53959
7.536,0.23047,0.52102
7.544,0.22461,0.50147
7.552,0.22461,0.47801
7.56,0.22461,0.45259
7.568,0.23047,0.42522
7.576,0.23047,0.39785
7.584,0.23047,0.3695
7.592,0.23047,0.34311
7.6,0.25,0.31769
7.608,0.29102,0.29521
7.616,0.30078,0.2737
7.624,0.31055,0.25611
7.632,0.34961,0.24242
7.64,0.38086,0.23363
7.648,0.36523,0.23069
7.656,0.3457,0.23167
7.664,0.30469,0.24047
7.672,0.27539,0.25709
7.68,0.29102,0.2825
7.688,0.26562,0.31476
7.696,0.21484,0.35288
7.704,0.17969,0.39394
7.712,0.16016,0.43597
7.72,0.16016,0.47801
7.728,0.16016,0.51711
7.736,0.15625,0.54741
7.744,0.14453,0.57283
7.752,0.14453,0.59726
7.76,0.15039,0.61975
7.768,0.15039,0.63832
7.776,0.15039,0.65396
7.784,0.16016,0.66569
7.792,0.18555,0.67546
7.8,0.29492,0.68231
7.808,0.42578,0.68719
7.816,0.50586,0.68915
7.824,0.51562,0.68915
7.832,0.099609,0.68719
7.84,0.03125,0.68328
7.848,0.13477,0.67742
7.856,0.16016,0.6696
7.864,0.17969,0.6608
7.872,0.17969,0.65005
7.88,0.18555,0.63734
7.888,0.19531,0.62268
7.896,0.19531,0.60704
7.904,0.20508,0.58847
7.912,0.20508,0.56989
7.92,0.21484,0.55034
7.928,0.21094,0.53079
7.936,0.2207,0.51417
7.944,0.22461,0.49951
7.952,0.23047,0.48387
7.96,0.23438,0.47019
7.968,0.24609,0.45748
7.976,0.25,0.44673
7.984,0.25586,0.43695
7.992,0.25586,0.42913
8,0.26562,0.42229
8.008,0.27539,0.41544
8.016,0.27539,0.4086
8.024,0.2793,0.40274
8.032,0.27539,0.39785
8.04,0.26562,0.39394
8.048,0.24609,0.38905
8.056,0.23047,0.38416
8.064,0.20508,0.38025
8.072,0.18555,0.37537
8.08,0.16016,0.37146
8.088,0.15625,0.36755
8.096,0.15039,0.36266
8.104,0.16016,0.35875
8.112,0.17578,0.35386
8.12,0.18555,0.34995
8.128,0.19531,0.34604
8.136,0.20508,0.34311
8.144,0.20508,0.34115
8.152,0.21094,0.33822
8.16,0.21484,0.33627
8.168,0.21094,0.33236
8.176,0.21484,0.32942
8.184,0.21094,0.32649
8.192,0.21484,0.32356
8.2,0.21094,0.32063
8.208,0.2207,0.31769
8.216,0.2207,0.31476
8.224,0.22461,0.31183
8.232,0.22461,0.30987
8.24,0.23047,0.3089
8.248,0.23047,0.30694
8.256,0.25,0.30499
8.264,0.29102,0.30205
8.272,0.30078,0.29814
8.28,0.30469,0.29521
8.288,0.34961,0.29228
8.296,0.37109,0.29228
8.304,0.37109,0.29619
8.312,0.33594,0.30596
8.32,0.31055,0.3216
8.328,0.27539,0.34409
8.336,0.28516,0.37048
8.344,0.25977,0.3998
8.352,0.2207,0.43597
8.36,0.18555,0.47703
8.368,0.17969,0.52004
8.376,0.16602,0.56207
8.384,0.16602,0.6002
8.392,0.16016,0.63539
8.4,0.15625,0.66471
8.408,0.16016,0.6911
8.416,0.15625,0.71261
8.424,0.16016,0.73021
8.432,0.16016,0.74194
8.44,0.16016,0.74976
8.448,0.18555,0.75758
8.456,0.29102,0.76344
8.464,0.41992,0.76735
8.472,0.49414,0.76931
8.48,0.51562,0.76931
8.488,0.125,0.76833
8.496,0.035156,0.7654
8.504,0.15039,0.76149
8.512,0.16602,0.75464
8.52,0.19531,0.74585
8.528,0.20117,0.73412
8.536,0.19531,0.72141
8.544,0.20117,0.70772
8.552,0.21094,0.6911
8.56,0.21484,0.67351
8.568,0.21094,0.65591
8.576,0.2207,0.63636
8.584,0.2207,0.61779
8.592,0.22461,0.59922
8.6,0.23047,0.5826
8.608,0.23438,0.56598
8.616,0.24023,0.55132
8.624,0.24609,0.53763
8.632,0.25,0.52688
8.64,0.26562,0.51711
8.648,0.26953,0.50733
8.656,0.27539,0.49756
8.664,0.26953,0.48974
8.672,0.28516,0.48094
8.68,0.28516,0.47312
8.688,0.28516,0.4653
8.696,0.27539,0.45846
8.704,0.25977,0.45161
8.712,0.24023,0.44477
8.72,0.22461,0.43695
8.728,0.19531,0.43011
8.736,0.17969,0.42424
8.744,0.16602,0.41935
8.752,0.16016,0.41349
8.76,0.16602,0.40762
8.768,0.17969,0.40078
8.776,0.19531,0.39492
8.784,0.21484,0.38905
8.792,0.22461,0.38319
8.8,0.22461,0.3783
8.808,0.22461,0.37341
8.816,0.23047,0.36852
8.824,0.23047,0.36266
8.832,0.23047,0.35777
8.84,0.23047,0.35386
8.848,0.23047,0.34995
8.856,0.23438,0.34604
8.864,0.23438,0.34115
8.872,0.23438,0.33724
8.88,0.24023,0.33236
8.888,0.25,0.32845
8.896,0.24023,0.32356
8.904,0.24609,0.32063
8.912,0.25,0.31574
8.92,0.2793,0.31183
8.928,0.29492,0.30792
8.936,0.30078,0.30596
8.944,0.32031,0.30401
8.952,0.35938,0.30303
8.96,0.37109,0.30596
8.968,0.3457,0.31183
8.976,0.33594,0.32454
8.984,0.2793,0.34506
8.992,0.29492,0.37243
9,0.2793,0.40665
9.008,0.25,0.44673
9.016,0.21094,0.48876
9.024,0.17969,0.53177
9.032,0.17578,0.56891
9.04,0.16602,0.6002
9.048,0.16016,0.63245
9.056,0.16016,0.66178
9.064,0.16602,0.68719
9.072,0.16016,0.70968
9.08,0.16016,0.72727
9.088,0.16602,0.74194
9.096,0.16602,0.75269
9.104,0.16992,0.76149
9.112,0.23438,0.76735
9.12,0.37109,0.77028
9.128,0.47461,0.77224
9.136,0.56055,0.77028
9.144,0.33984,0.76735
9.152,0.080078,0.76344
9.16,0.15039,0.75758
9.168,0.17578,0.75073
9.176,0.17969,0.74194
9.184,0.18555,0.73118
9.192,0.19531,0.7175
9.2,0.20117,0.70186
9.208,0.18945,0.68426
9.216,0.19531,0.66569
9.224,0.21094,0.64614
9.232,0.21094,0.62757
9.24,0.2207,0.61095
9.248,0.2207,0.59335
9.256,0.22461,0.57478
9.264,0.23047,0.55718
9.272,0.23047,0.54154
9.28,0.23047,0.5259
9.288,0.24023,0.5132
9.296,0.24609,0.50049
9.304,0.25586,0.49071
9.312,0.25977,0.48192
9.32,0.26562,0.47312
9.328,0.25586,0.4653
9.336,0.26562,0.45846
9.344,0.26953,0.45259
9.352,0.26953,0.44673
9.36,0.25586,0.43988
9.368,0.23438,0.43304
9.376,0.21094,0.42717
9.384,0.18945,0.42033
9.392,0.16992,0.41349
9.4,0.16602,0.40665
9.408,0.15625,0.3998
9.416,0.16016,0.39394
9.424,0.17969,0.38807
9.432,0.19531,0.38319
9.44,0.20508,0.37928
9.448,0.21094,0.37439
9.456,0.22461,0.36852
9.464,0.23047,0.36266
9.472,0.23047,0.35777
9.48,0.23047,0.35191
9.488,0.23438,0.34702
9.496,0.23047,0.34213
9.504,0.24023,0.33822
9.512,0.23438,0.33431
9.52,0.23438,0.3304
9.528,0.23438,0.32649
9.536,0.24609,0.32454
9.544,0.24023,0.3216
9.552,0.24609,0.31867
9.56,0.24023,0.31378
9.568,0.25586,0.30987
9.576,0.27539,0.30499
9.584,0.30469,0.30108
9.592,0.31055,0.29717
9.6,0.33594,0.29326
9.608,0.37109,0.29032
9.616,0.39453,0.2913
9.624,0.36523,0.29521
9.632,0.33984,0.30205
9.64,0.29492,0.31378
9.648,0.2793,0.33236
9.656,0.30078,0.35777
9.664,0.25977,0.39003
9.672,0.2207,0.42522
9.68,0.17969,0.46334
9.688,0.17969,0.50147
9.696,0.16602,0.53861
9.704,0.16602,0.57185
9.712,0.15625,0.60117
9.72,0.16016,0.62659
9.728,0.16602,0.64516
9.736,0.16992,0.65885
9.744,0.16992,0.67058
9.752,0.17578,0.68133
9.76,0.17969,0.68915
9.768,0.23438,0.69599
9.776,0.37109,0.6999
9.784,0.49023,0.70283
9.792,0.5957,0.70479
9.8,0.38477,0.70479
9.808,0.10547,0.70186
9.816,0.16992,0.69795
9.824,0.19531,0.6911
9.832,0.16992,0.68426
9.84,0.17578,0.67546
9.848,0.17578,0.66471
9.856,0.17969,0.65103
9.864,0.17969,0.63636
9.872,0.17969,0.61975
9.88,0.18945,0.60117
9.888,0.20508,0.5826
9.896,0.20117,0.56403
9.904,0.20508,0.54545
9.912,0.20508,0.52688
9.92,0.21484,0.51026
9.928,0.21484,0.49658
9.936,0.22461,0.48485
9.944,0.23047,0.4741
9.952,0.24023,0.46334
9.96,0.24023,0.45357
9.968,0.24609,0.44477
9.976,0.24609,0.43597
9.984,0.25586,0.42815
9.992,0.24609,0.42033
10,0.25,0.41251
10.008,0.24023,0.40567
10.016,0.23047,0.39883
10.024,0.21094,0.39296
10.032,0.18945,0.38807
10.04,0.17578,0.38416
10.048,0.15625,0.37928
10.056,0.13477,0.37341
10.064,0.13477,0.36755
10.072,0.13477,0.36168
10.08,0.15625,0.35582
10.088,0.17578,0.34995
10.096,0.18555,0.34311
10.104,0.20508,0.33724
10.112,0.21094,0.33236
10.12,0.21484,0.32747
10.128,0.21484,0.32454
10.136,0.2207,0.32454
10.144,0.21484,0.32551
10.152,0.2207,0.32942
10.16,0.22461,0.33627
10.168,0.23047,0.34409
10.176,0.23047,0.35288
10.184,0.22461,0.3607
10.192,0.23047,0.36657
10.2,0.23438,0.37048
10.208,0.24023,0.37243
10.216,0.23438,0.37341
10.224,0.24609,0.37341
10.232,0.26953,0.37243
10.24,0.30078,0.37146
10.248,0.30078,0.3695
10.256,0.31445,0.36755
10.264,0.34961,0.36559
10.272,0.38086,0.36364
10.28,0.35938,0.36461
10.288,0.33984,0.36755
10.296,0.29492,0.37537
10.304,0.2793,0.39003
10.312,0.30078,0.41153
10.32,0.26953,0.43793
10.328,0.22461,0.4653
10.336,0.19531,0.49267
10.344,0.17969,0.52493
10.352,0.17969,0.55816
10.36,0.16992,0.59042
10.368,0.16602,0.62072
10.376,0.16016,0.64809
10.384,0.16016,0.67253
10.392,0.16602,0.69404
10.4,0.16602,0.71163
10.408,0.16602,0.72532
10.416,0.17578,0.73607
10.424,0.21484,0.74389
10.432,0.33594,0.74682
10.44,0.45508,0.74585
10.448,0.53906,0.74487
10.456,0.41016,0.74096
10.464,0.064453,0.73705
10.472,0.041016,0.73021
10.48,0.14453,0.72141
10.488,0.16016,0.71163
10.496,0.17969,0.69892
10.504,0.18555,0.68328
10.512,0.18945,0.66667
10.52,0.19531,0.64712
10.528,0.19531,0.62854
10.536,0.20508,0.60899
10.544,0.20508,0.58749
10.552,0.20508,0.56403
10.56,0.21094,0.53959
10.568,0.21484,0.51515
10.576,0.22461,0.49267
10.584,0.23047,0.47019
10.592,0.24023,0.44966
10.6,0.24609,0.42913
10.608,0.25586,0.41153
10.616,0.25586,0.39492
10.624,0.26562,0.38025
10.632,0.26953,0.3695
10.64,0.27539,0.3607
10.648,0.27539,0.35191
10.656,0.27539,0.34213
10.664,0.26562,0.33333
10.672,0.25586,0.32454
10.68,0.24023,0.31574
10.688,0.22461,0.30792
10.696,0.20508,0.3001
10.704,0.17969,0.29326
10.712,0.16602,0.28641
10.72,0.16016,0.28055
10.728,0.15625,0.27664
10.736,0.16602,0.2737
10.744,0.17969,0.26882
10.752,0.20117,0.26491
10.76,0.20508,0.26002
10.768,0.21094,0.25611
10.776,0.2207,0.2522
10.784,0.22461,0.24829
10.792,0.2207,0.24438
10.8,0.2207,0.24242
10.808,0.21484,0.23949
10.816,0.2207,0.23656
10.824,0.22461,0.2346
10.832,0.22461,0.23363
10.84,0.22461,0.23363
10.848,0.23047,0.23363
10.856,0.23047,0.23265
10.864,0.23047,0.23167
10.872,0.22461,0.23069
10.88,0.23047,0.22874
10.888,0.26562,0.22776
10.896,0.29492,0.22581
10.904,0.30078,0.22385
10.912,0.31445,0.22287
10.92,0.35547,0.22385
10.928,0.37109,0.22678
10.936,0.35938,0.23265
10.944,0.33594,0.24242
10.952,0.29102,0.25806
10.96,0.26953,0.28055
10.968,0.28516,0.30987
10.976,0.24609,0.34506
10.984,0.20117,0.38514
10.992,0.16992,0.42815
11,0.16016,0.47116
11.008,0.15625,0.5132
11.016,0.16016,0.5523
11.024,0.15625,0.58749
11.032,0.15039,0.61486
11.04,0.15625,0.63734
11.048,0.15039,0.65787
11.056,0.15625,0.67742
11.064,0.16016,0.69306
11.072,0.16992,0.70674
11.08,0.20508,0.7175
11.088,0.33984,0.72727
11.096,0.44922,0.73412
11.104,0.51953,0.73803
11.112,0.38086,0.74096
11.12,0.050781,0.74096
11.128,0.025391,0.73998
11.136,0.13477,0.73705
11.144,0.15625,0.73216
11.152,0.17969,0.7263
11.16,0.18555,0.71848
11.168,0.19531,0.7087
11.176,0.18945,0.69599
11.184,0.20117,0.68231
11.192,0.19531,0.66764
11.2,0.20117,0.65103
11.208,0.20508,0.63343
11.216,0.21484,0.61486
11.224,0.22461,0.59629
11.232,0.22461,0.58065
11.24,0.23047,0.56598
11.248,0.23047,0.55034
11.256,0.23438,0.53666
11.264,0.24609,0.52493
11.272,0.25586,0.51417
11.28,0.25977,0.5044
11.288,0.26953,0.4956
11.296,0.27539,0.48778
11.304,0.2793,0.48094
11.312,0.2793,0.47312
11.32,0.27539,0.4653
11.328,0.25977,0.46334
11.336,0.25,0.46334
11.344,0.23047,0.46041
11.352,0.21094,0.4565
11.36,0.18555,0.45161
11.368,0.16992,0.44673
11.376,0.16016,0.44184
11.384,0.16602,0.43695
11.392,0.17578,0.43109
11.4,0.18555,0.42522
11.408,0.19531,0.42033
11.416,0.20508,0.41447
11.424,0.20508,0.40958
11.432,0.21094,0.40567
11.44,0.21484,0.40274
11.448,0.21094,0.3998
11.456,0.2207,0.39589
11.464,0.22461,0.39198
11.472,0.23047,0.38807
11.48,0.22461,0.38416
11.488,0.22461,0.38123
11.496,0.23047,0.37732
11.504,0.23047,0.37341
11.512,0.23047,0.3695
11.52,0.23047,0.36559
11.528,0.23047,0.36266
11.536,0.23047,0.3607
11.544,0.24023,0.35777
11.552,0.28516,0.35484
11.56,0.30078,0.35191
11.568,0.30469,0.34897
11.576,0.33008,0.348
11.584,0.37109,0.348
11.592,0.38477,0.35093
11.6,0.35547,0.35777
11.608,0.33594,0.37146
11.616,0.29102,0.39198
11.624,0.30078,0.41447
11.632,0.2793,0.43988
11.64,0.24023,0.47214
11.648,0.20117,0.50929
11.656,0.17969,0.54839
11.664,0.17578,0.58651
11.672,0.16992,0.62268
11.68,0.16016,0.65494
11.688,0.16602,0.68328
11.696,0.16992,0.70772
11.704,0.16602,0.72727
11.712,0.16602,0.74487
11.72,0.16992,0.75855
11.728,0.16602,0.76735
11.736,0.17969,0.77322
11.744,0.24609,0.7781
11.752,0.39453,0.78201
11.76,0.47461,0.78495
11.768,0.51953,0.78495
11.776,0.26953,0.78495
11.784,0.035156,0.78201
11.792,0.12109,0.77908
11.8,0.15625,0.77615
11.808,0.18555,0.77126
11.816,0.20117,0.76735
11.824,0.20117,0.76149
11.832,0.20508,0.75464
11.84,0.21094,0.74682
11.848,0.21094,0.73705
11.856,0.21484,0.72727
11.864,0.2207,0.71652
11.872,0.22461,0.70577
11.88,0.23047,0.69599
11.888,0.23438,0.68719
11.896,0.24023,0.67937
11.904,0.24609,0.67253
11.912,0.25,0.66569
11.92,0.25977,0.65982
11.928,0.25977,0.65396
11.936,0.26953,0.64712
11.944,0.27539,0.64125
11.952,0.28516,0.63539
11.96,0.29492,0.6305
11.968,0.30078,0.62561
11.976,0.29102,0.6217
11.984,0.29492,0.61779
11.992,0.2793,0.6129
12,0.25977,0.60802
12.008,0.24609,0.60215
12.016,0.2207,0.59531
12.024,0.20117,0.58847
12.032,0.17969,0.58162
12.04,0.16602,0.57283
12.048,0.16992,0.56403
12.056,0.17969,0.55327
12.064,0.20117,0.54252
12.072,0.21094,0.53177
12.08,0.21484,0.52199
12.088,0.22461,0.51222
12.096,0.22461,0.5044
12.104,0.23047,0.49658
12.112,0.2207,0.48876
12.12,0.22461,0.48192
12.128,0.22461,0.47605
12.136,0.23047,0.47019
12.144,0.22461,0.46334
12.152,0.22461,0.45552
12.16,0.22461,0.4477
12.168,0.23047,0.43793
12.176,0.22461,0.42717
12.184,0.23047,0.41642
12.192,0.23047,0.40567
12.2,0.24023,0.39394
12.208,0.26953,0.38221
12.216,0.30078,0.37048
12.224,0.30078,0.36168
12.232,0.31445,0.35386
12.24,0.35547,0.34604
12.248,0.38086,0.34018
12.256,0.38477,0.33724
12.264,0.3457,0.33822
12.272,0.30469,0.34604
12.28,0.2793,0.3607
12.288,0.30078,0.38221
12.296,0.25977,0.4086
12.304,0.21484,0.43891
12.312,0.17969,0.47214
12.32,0.17578,0.50635
12.328,0.16602,0.5347
12.336,0.16016,0.55914
12.344,0.15039,0.58358
12.352,0.15625,0.60508
12.36,0.14453,0.62463
12.368,0.15039,0.64027
12.376,0.15625,0.65298
12.384,0.16016,0.66373
12.392,0.16016,0.67155
12.4,0.21094,0.67742
12.408,0.33008,0.68133
12.416,0.43945,0.68328
12.424,0.51953,0.68231
12.432,0.38086,0.68035
12.44,0.054688,0.6784
12.448,0.041016,0.67449
12.456,0.14062,0.6696
12.464,0.15625,0.66276
12.472,0.17969,0.65396
12.48,0.17969,0.64321
12.488,0.18555,0.63148
12.496,0.18555,0.61779
12.504,0.19531,0.60215
12.512,0.20117,0.58553
12.52,0.20508,0.56891
12.528,0.20508,0.55327
12.536,0.20508,0.53861
12.544,0.20508,0.52395
12.552,0.21484,0.50929
12.56,0.21484,0.49462
12.568,0.23047,0.48192
12.576,0.23438,0.47019
12.584,0.24609,0.46041
12.592,0.24023,0.45064
12.6,0.25,0.44282
12.608,0.25586,0.43597
12.616,0.25977,0.43011
12.624,0.26562,0.42522
12.632,0.26562,0.42033
12.64,0.25586,0.41642
12.648,0.25586,0.41153
12.656,0.24023,0.40665
12.664,0.2207,0.40176
12.672,0.20117,0.39785
12.68,0.17578,0.39296
12.688,0.15625,0.38905
12.696,0.14453,0.38612
12.704,0.15039,0.38514
12.712,0.15625,0.38612
12.72,0.17969,0.38807
12.728,0.18555,0.39101
12.736,0.20117,0.39589
12.744,0.20508,0.40176
12.752,0.21094,0.40958
12.76,0.21484,0.41838
12.768,0.21484,0.42717
12.776,0.21094,0.43695
12.784,0.2207,0.44575
12.792,0.21484,0.45455
12.8,0.2207,0.46139
12.808,0.21484,0.46725
12.816,0.2207,0.47116
12.824,0.22461,0.47312
12.832,0.23047,0.47312
12.84,0.23047,0.47214
12.848,0.2207,0.46921
12.856,0.22461,0.46334
12.864,0.24023,0.4565
12.872,0.28516,0.4477
12.88,0.29492,0.43891
12.888,0.29492,0.43011
12.896,0.33594,0.42326
12.904,0.36523,0.41838
12.912,0.36523,0.4174
12.92,0.33008,0.42033
12.928,0.30469,0.42717
12.936,0.26953,0.43793
12.944,0.2793,0.45552
12.952,0.25977,0.47996
12.96,0.21484,0.50929
12.968,0.17969,0.54154
12.976,0.16602,0.57576
12.984,0.15625,0.60997
12.992,0.15039,0.64223
13,0.15625,0.67253
13.008,0.14453,0.69892
13.016,0.15039,0.72141
13.024,0.14062,0.73803
13.032,0.14453,0.74976
13.04,0.14453,0.76051
13.048,0.14453,0.76833
13.056,0.16992,0.77517
13.064,0.26953,0.7781
13.072,0.4043,0.78006
13.08,0.52539,0.7781
13.088,0.56055,0.77419
13.096,0.16602,0.76833
13.104,0.080078,0.76149
13.112,0.17969,0.75171
13.12,0.16602,0.73998
13.128,0.17578,0.72727
13.136,0.18555,0.71359
13.144,0.17969,0.69795
13.152,0.18945,0.67937
13.16,0.19531,0.65787
13.168,0.20117,0.63539
13.176,0.19531,0.61095
13.184,0.20117,0.58749
13.192,0.20508,0.56305
13.2,0.21484,0.54057
13.208,0.22461,0.51906
13.216,0.22461,0.49853
13.224,0.23047,0.48192
13.232,0.23438,0.46725
13.24,0.24023,0.45259
13.248,0.25,0.43793
13.256,0.25,0.42424
13.264,0.25586,0.41251
13.272,0.26562,0.40176
13.28,0.26562,0.39101
13.288,0.26562,0.38221
13.296,0.25977,0.37439
13.304,0.26562,0.36657
13.312,0.24023,0.35875
13.32,0.2207,0.35093
13.328,0.20117,0.34506
13.336,0.17969,0.34018
13.344,0.16016,0.33529
13.352,0.15625,0.32942
13.36,0.14453,0.32356
13.368,0.16016,0.31769
13.376,0.17578,0.29717
13.384,0.19531,0.26979
13.392,0.20508,0.25318
13.4,0.2207,0.2434
13.408,0.2207,0.23656
13.416,0.22461,0.23167
13.424,0.2207,0.22874
13.432,0.2207,0.22678
13.44,0.23047,0.22385
13.448,0.23047,0.22092
13.456,0.23047,0.21701
13.464,0.23047,0.21408
13.472,0.23047,0.21114
13.48,0.23047,0.20919
13.488,0.23047,0.20626
13.496,0.23047,0.2043
13.504,0.23438,0.20235
13.512,0.23047,0.20039
13.52,0.24609,0.19941
13.528,0.27539,0.19844
13.536,0.30078,0.19648
13.544,0.29492,0.19453
13.552,0.32422,0.19355
13.56,0.35938,0.19257
13.568,0.38086,0.19355
13.576,0.35938,0.19941
13.584,0.33984,0.21017
13.592,0.29102,0.22776
13.6,0.27539,0.25318
13.608,0.29492,0.28543
13.616,0.25977,0.32356
13.624,0.21484,0.3607
13.632,0.17969,0.39589
13.64,0.17578,0.43597
13.648,0.16992,0.47703
13.656,0.15625,0.51613
13.664,0.16016,0.55132
13.672,0.15625,0.58162
13.68,0.15625,0.60704
13.688,0.16016,0.62854
13.696,0.16602,0.64614
13.704,0.16992,0.65982
13.712,0.16602,0.6696
13.72,0.21484,0.67546
13.728,0.34961,0.6784
13.736,0.4707,0.68035
13.744,0.59961,0.68133
13.752,0.42969,0.68133
13.76,0.12109,0.67937
13.768,0.16992,0.67546
13.776,0.19531,0.6696
13.784,0.17969,0.6608
13.792,0.18555,0.65005
13.8,0.18555,0.63734
13.808,0.17969,0.6217
13.816,0.17969,0.60411
13.824,0.17969,0.58749
13.832,0.18555,0.57087
13.84,0.18945,0.5523
13.848,0.19531,0.53275
13.856,0.20117,0.5132
13.864,0.20508,0.49365
13.872,0.20508,0.47605
13.88,0.21094,0.45943
13.888,0.2207,0.44477
13.896,0.23047,0.43206
13.904,0.24023,0.41935
13.912,0.24023,0.4086
13.92,0.25586,0.3998
13.928,0.25586,0.39296
13.936,0.25586,0.38514
13.944,0.25586,0.37732
13.952,0.25586,0.37048
13.96,0.24609,0.36266
13.968,0.23438,0.35582
13.976,0.22461,0.34897
13.984,0.20508,0.34311
13.992,0.17969,0.33724
14,0.16602,0.33138
14.008,0.14062,0.32551
14.016,0.13477,0.31965
14.024,0.13477,0.31476
14.032,0.16016,0.31085
14.04,0.17969,0.30596
14.048,0.19531,0.30108
14.056,0.20508,0.29619
14.064,0.21484,0.2913
14.072,0.22461,0.28641
14.08,0.23047,0.28152
14.088,0.23047,0.27566
14.096,0.23047,0.27175
14.104,0.23047,0.26882
14.112,0.23047,0.26686
14.12,0.24023,0.26784
14.128,0.24023,0.27077
14.136,0.24609,0.27566
14.144,0.24609,0.2825
14.152,0.24609,0.29032
14.16,0.24023,0.29912
14.168,0.24609,0.30694
14.176,0.24609,0.31476
14.184,0.26953,0.3216
14.192,0.30078,0.32649
14.2,0.31445,0.3304
14.208,0.31445,0.33431
14.216,0.3457,0.34018
14.224,0.375,0.34702
14.232,0.38477,0.35679
14.24,0.34961,0.37146
14.248,0.32422,0.39101
14.256,0.2793,0.41642
14.264,0.30078,0.4477
14.272,0.28516,0.48485
14.28,0.24023,0.5259
14.288,0.20117,0.56891
14.296,0.17969,0.6129
14.304,0.17578,0.65591
14.312,0.16602,0.69599
14.32,0.16602,0.72825
14.328,0.16602,0.75464
14.336,0.16602,0.78104
14.344,0.16602,0.80547
14.352,0.16602,0.82698
14.36,0.16602,0.84457
14.368,0.16992,0.86022
14.376,0.18555,0.87195
14.384,0.26953,0.88074
14.392,0.41016,0.88661
14.4,0.50977,0.88954
14.408,0.55078,0.88954
14.416,0.2207,0.88759
14.424,0.050781,0.88172
14.432,0.14062,0.87292
14.44,0.16016,0.86217
14.448,0.18555,0.84751
14.456,0.19531,0.83089
14.464,0.18945,0.80938
14.472,0.20117,0.78592
14.48,0.20117,0.75953
14.488,0.20508,0.73021
14.496,0.20508,0.69892
14.504,0.21094,0.66569
14.512,0.21484,0.63245
14.52,0.2207,0.60313
14.528,0.2207,0.57674
14.536,0.23047,0.54741
14.544,0.23047,0.51906
14.552,0.24609,0.49169
14.56,0.25,0.46628
14.568,0.25977,0.44282
14.576,0.26953,0.42131
14.584,0.27539,0.40176
14.592,0.27539,0.38319
14.6,0.2793,0.36559
14.608,0.27539,0.34897
14.616,0.27539,0.33333
14.624,0.26953,0.3216
14.632,0.26562,0.31085
14.64,0.25,0.29912
14.648,0.23047,0.28641
14.656,0.21094,0.2737
14.664,0.18945,0.26197
14.672,0.17578,0.25024
14.68,0.16992,0.23949
14.688,0.17578,0.22972
14.696,0.17969,0.21994
14.704,0.20117,0.21114
14.712,0.21094,0.20235
14.72,0.21484,0.19746
14.728,0.2207,0.19355
14.736,0.23047,0.18768
14.744,0.22461,0.1828
14.752,0.23047,0.17791
14.76,0.22461,0.17302
14.768,0.23047,0.16813
14.776,0.22461,0.16325
14.784,0.23047,0.15934
14.792,0.23047,0.15543
14.8,0.23047,0.15249
14.808,0.23047,0.14956
14.816,0.23438,0.14663
14.824,0.23047,0.14663
14.832,0.23047,0.14761
14.84,0.23438,0.14663
14.848,0.25586,0.14565
14.856,0.28516,0.14467
14.864,0.30078,0.1437
14.872,0.30078,0.14272
14.88,0.3457,0.1437
14.888,0.37109,0.14663
14.896,0.375,0.15347
14.904,0.3457,0.16716
14.912,0.32031,0.18768
14.92,0.27539,0.21212
14.928,0.29102,0.24145
14.936,0.26953,0.27859
14.944,0.22461,0.32258
14.952,0.19531,0.3695
14.96,0.16992,0.4174
14.968,0.16992,0.46334
14.976,0.16016,0.50635
14.984,0.16016,0.54545
14.992,0.16016,0.57967
15,0.15625,0.60997
15.008,0.15039,0.63441
15.016,0.16016,0.65591
15.024,0.16016,0.67058
15.032,0.16602,0.68133
15.04,0.18945,0.69208
15.048,0.28516,0.70088
15.056,0.41602,0.70674
15.064,0.49414,0.71163
15.072,0.52539,0.71457
15.08,0.18555,0.71554
15.088,0.041016,0.71359
15.096,0.13477,0.71065
15.104,0.16016,0.70479
15.112,0.17969,0.69697
15.12,0.19531,0.68719
15.128,0.19531,0.67644
15.136,0.20117,0.66276
15.144,0.19531,0.64712
15.152,0.20508,0.62854
15.16,0.20508,0.60899
15.168,0.21484,0.58944
15.176,0.21484,0.56891
15.184,0.23047,0.54936
15.192,0.23047,0.52981
15.2,0.24023,0.51222
15.208,0.24023,0.49462
15.216,0.25586,0.48192
15.224,0.25586,0.47019
15.232,0.25977,0.45846
15.24,0.26953,0.44868
15.248,0.2793,0.43891
15.256,0.28516,0.43109
15.264,0.28516,0.42326
15.272,0.29102,0.41447
15.28,0.29102,0.40567
15.288,0.2793,0.3998
15.296,0.26953,0.39394
15.304,0.25586,0.38807
15.312,0.23438,0.38221
15.32,0.21484,0.37732
15.328,0.18945,0.37243
15.336,0.17969,0.36755
15.344,0.16602,0.36266
15.352,0.17578,0.35679
15.36,0.17969,0.35093
15.368,0.20508,0.34604
15.376,0.21094,0.34018
15.384,0.2207,0.33431
15.392,0.2207,0.32845
15.4,0.23047,0.32258
15.408,0.23047,0.31769
15.416,0.23438,0.31378
15.424,0.23438,0.32356
15.432,0.24023,0.34018
15.44,0.23438,0.34702
15.448,0.24023,0.34897
15.456,0.23438,0.34897
15.464,0.24023,0.348
15.472,0.23438,0.34604
15.48,0.24023,0.34409
15.488,0.24609,0.34213
15.496,0.23438,0.34018
15.504,0.24609,0.33724
15.512,0.26953,0.33431
15.52,0.30469,0.33236
15.528,0.30469,0.33138
15.536,0.33008,0.3304
15.544,0.36523,0.32942
15.552,0.39062,0.3304
15.56,0.37109,0.33431
15.568,0.3457,0.34115
15.576,0.30078,0.35288
15.584,0.2793,0.3695
15.592,0.30078,0.39198
15.6,0.26562,0.41838
15.608,0.21484,0.44868
15.616,0.18555,0.47507
15.624,0.17969,0.50049
15.632,0.17578,0.52884
15.64,0.16602,0.55523
15.648,0.16602,0.58065
15.656,0.16992,0.60411
15.664,0.16602,0.62268
15.672,0.16602,0.6393
15.68,0.16992,0.65298
15.688,0.17578,0.66373
15.696,0.16992,0.67155
15.704,0.21484,0.6784
15.712,0.3457,0.68231
15.72,0.45508,0.68426
15.728,0.53516,0.68426
15.736,0.42578,0.68328
15.744,0.080078,0.68231
15.752,0.044922,0.67937
15.76,0.16016,0.67449
15.768,0.17969,0.6696
15.776,0.20508,0.66178
15.784,0.21484,0.65396
15.792,0.21094,0.64321
15.8,0.2207,0.63245
15.808,0.2207,0.61975
15.816,0.22461,0.60704
15.824,0.22461,0.59433
15.832,0.23438,0.57967
15.84,0.24023,0.565
15.848,0.24609,0.55034
15.856,0.25,0.53666
15.864,0.25586,0.52297
15.872,0.25977,0.51026
15.88,0.26953,0.49951
15.888,0.26562,0.48974
15.896,0.27539,0.47996
15.904,0.2793,0.47214
15.912,0.29102,0.4653
15.92,0.30078,0.45943
15.928,0.29492,0.45455
15.936,0.30078,0.44966
15.944,0.29492,0.44379
15.952,0.28516,0.43891
15.96,0.26953,0.43402
15.968,0.25,0.42913
15.976,0.23047,0.42326
15.984,0.21484,0.41935
15.992,0.18945,0.41447
16,0.18555,0.41056
16.008,0.17969,0.40665
16.016,0.17969,0.40274
16.024,0.18945,0.3998
16.032,0.21094,0.39589
16.04,0.21484,0.39296
16.048,0.22461,0.38905
16.056,0.22461,0.38514
16.064,0.23047,0.38025
16.072,0.23047,0.37634
16.08,0.23047,0.37243
16.088,0.23438,0.3695
16.096,0.24023,0.36755
16.104,0.24609,0.36657
16.112,0.24023,0.36755
16.12,0.24609,0.37048
16.128,0.23438,0.37439
16.136,0.24609,0.38025
16.144,0.23438,0.3871
16.152,0.24609,0.39492
16.16,0.24023,0.40274
16.168,0.25977,0.40958
16.176,0.29492,0.41544
16.184,0.31055,0.42033
16.192,0.31445,0.42424
16.2,0.35547,0.42815
16.208,0.38086,0.43206
16.216,0.39062,0.43597
16.224,0.3457,0.44086
16.232,0.32031,0.44868
16.24,0.2793,0.46139
16.248,0.30078,0.47898
16.256,0.27539,0.50147
16.264,0.23438,0.52786
16.272,0.19531,0.55621
16.28,0.17969,0.58749
16.288,0.16992,0.61877
16.296,0.16992,0.65494
16.304,0.16602,0.68524
16.312,0.16016,0.70577
16.32,0.16992,0.72141
16.328,0.16992,0.73412
16.336,0.16602,0.74682
16.344,0.16602,0.75758
16.352,0.16992,0.76637
16.36,0.19531,0.77322
16.368,0.29492,0.7781
16.376,0.41992,0.78006
16.384,0.5,0.78006
16.392,0.52539,0.77713
16.4,0.13477,0.77322
16.408,0.041016,0.76735
16.416,0.15039,0.75953
16.424,0.16016,0.75073
16.432,0.19531,0.73998
16.44,0.18945,0.72727
16.448,0.20117,0.71261
16.456,0.20117,0.69697
16.464,0.20508,0.6784
16.472,0.21094,0.65885
16.48,0.21484,0.63734
16.488,0.2207,0.61486
16.496,0.22461,0.59238
16.504,0.22461,0.56989
16.512,0.23047,0.54839
16.52,0.23047,0.52884
16.528,0.23438,0.51222
16.536,0.24609,0.49462
16.544,0.24609,0.47801
16.552,0.25586,0.46237
16.56,0.26953,0.4477
16.568,0.26562,0.43402
16.576,0.27539,0.42131
16.584,0.28516,0.41056
16.592,0.28516,0.39883
16.6,0.2793,0.38905
16.608,0.26953,0.37928
16.616,0.25977,0.37146
16.624,0.24023,0.36364
16.632,0.2207,0.35679
16.64,0.19531,0.34897
16.648,0.17969,0.34213
16.656,0.16016,0.33431
16.664,0.16016,0.32747
16.672,0.16602,0.32063
16.68,0.18555,0.31378
16.688,0.19531,0.30792
16.696,0.20508,0.30303
16.704,0.21484,0.29814
16.712,0.2207,0.29423
16.72,0.22461,0.2913
16.728,0.2207,0.28935
16.736,0.22461,0.28641
16.744,0.22461,0.28348
16.752,0.23047,0.28055
16.76,0.2207,0.27761
16.768,0.2207,0.27566
16.776,0.21484,0.27273
16.784,0.22461,0.27077
16.792,0.2207,0.26882
16.8,0.22461,0.26686
16.808,0.22461,0.26491
16.816,0.22461,0.26393
16.824,0.22461,0.26295
16.832,0.25977,0.261
16.84,0.28516,0.25904
16.848,0.29102,0.25709
16.856,0.30469,0.25611
16.864,0.33984,0.25513
16.872,0.36523,0.25709
16.88,0.34961,0.261
16.888,0.33594,0.26979
16.896,0.29102,0.28348
16.904,0.27539,0.30205
16.912,0.29102,0.32551
16.92,0.25977,0.35093
16.928,0.21094,0.37634
16.936,0.16992,0.40762
16.944,0.16016,0.43988
16.952,0.16016,0.47214
16.96,0.15625,0.50342
16.968,0.15625,0.53079
16.976,0.15625,0.55523
16.984,0.15039,0.57478
16.992,0.14453,0.59238
17,0.15625,0.60606
17.008,0.15039,0.61681
17.016,0.16016,0.62366
17.024,0.20117,0.62854
17.032,0.33594,0.63245
17.04,0.44531,0.63441
17.048,0.56055,0.63636
17.056,0.41992,0.63636
17.064,0.095703,0.63441
17.072,0.085938,0.63148
17.08,0.17969,0.62659
17.088,0.16992,0.61975
17.096,0.17969,0.61193
17.104,0.17969,0.60313
17.112,0.17969,0.59335
17.12,0.18945,0.58358
17.128,0.18945,0.57087
17.136,0.18555,0.55816
17.144,0.19531,0.54448
17.152,0.20508,0.52981
17.16,0.20508,0.51613
17.168,0.21484,0.50244
17.176,0.22461,0.48876
17.184,0.23047,0.47605
17.192,0.23047,0.46432
17.2,0.24609,0.45455
17.208,0.25,0.44477
17.216,0.25586,0.43793
17.224,0.25586,0.43109
17.232,0.25586,0.42522
17.24,0.25586,0.41838
17.248,0.26953,0.41251
17.256,0.26562,0.40665
17.264,0.27539,0.40078
17.272,0.25586,0.39589
17.28,0.23438,0.39003
17.288,0.21484,0.38514
17.296,0.19531,0.38025
17.304,0.17578,0.37634
17.312,0.16016,0.37243
17.32,0.14453,0.36852
17.328,0.14453,0.36364
17.336,0.16016,0.3607
17.344,0.16992,0.35679
17.352,0.18945,0.35288
17.36,0.20508,0.34995
17.368,0.2207,0.34604
17.376,0.2207,0.34213
17.384,0.23047,0.3392
17.392,0.23047,0.33529
17.4,0.22461,0.33138
17.408,0.2207,0.32845
17.416,0.23047,0.32551
17.424,0.23047,0.32356
17.432,0.23438,0.3216
17.44,0.23047,0.31867
17.448,0.23438,0.31574
17.456,0.23438,0.31281
17.464,0.24609,0.31085
17.472,0.24609,0.30694
17.48,0.25,0.30205
17.488,0.25586,0.29814
17.496,0.29492,0.29521
17.504,0.31055,0.29228
17.512,0.31055,0.28935
17.52,0.3457,0.28837
17.528,0.37109,0.28739
17.536,0.375,0.28739
17.544,0.3457,0.29032
17.552,0.32422,0.29619
17.56,0.27539,0.30792
17.568,0.30078,0.32454
17.576,0.2793,0.34604
17.584,0.24609,0.37243
17.592,0.20117,0.40176
17.6,0.17969,0.43206
17.608,0.17578,0.46334
17.616,0.16992,0.48876
17.624,0.16602,0.51026
17.632,0.16602,0.53177
17.64,0.16602,0.5523
17.648,0.16992,0.56891
17.656,0.16602,0.58358
17.664,0.16992,0.59531
17.672,0.16016,0.60411
17.68,0.18555,0.61095
17.688,0.26953,0.61681
17.696,0.4043,0.6217
17.704,0.53516,0.62561
17.712,0.5957,0.62854
17.72,0.25586,0.6305
17.728,0.12109,0.63343
17.736,0.19531,0.63636
17.744,0.17969,0.63832
17.752,0.17578,0.6393
17.76,0.17969,0.63734
17.768,0.17578,0.63539
17.776,0.17969,0.63148
17.784,0.17578,0.62561
17.792,0.17578,0.61877
17.8,0.17969,0.61095
17.808,0.18555,0.60215
17.816,0.20117,0.59433
17.824,0.20117,0.58553
17.832,0.20508,0.57576
17.84,0.20508,0.565
17.848,0.21094,0.55621
17.856,0.2207,0.54643
17.864,0.23047,0.53861
17.872,0.23047,0.53177
17.88,0.24023,0.52688
17.888,0.23438,0.52199
17.896,0.24023,0.51808
17.904,0.25,0.51417
17.912,0.25,0.51124
17.92,0.25586,0.50733
17.928,0.24023,0.50342
17.936,0.2207,0.49951
17.944,0.20508,0.4956
17.952,0.17969,0.49071
17.96,0.16016,0.48583
17.968,0.14062,0.47996
17.976,0.125,0.47507
17.984,0.12109,0.46823
17.992,0.13477,0.46237
18,0.15039,0.45552
18.008,0.17578,0.44868
18.016,0.18555,0.44184
18.024,0.19531,0.435
18.032,0.20508,0.42717
18.04,0.20508,0.41838
18.048,0.21484,0.4086
18.056,0.2207,0.39785
18.064,0.22461,0.3871
18.072,0.22461,0.37634
18.08,0.23047,0.36657
18.088,0.23047,0.35582
18.096,0.23047,0.34604
18.104,0.23047,0.33627
18.112,0.23438,0.32747
18.12,0.23438,0.32063
18.128,0.24023,0.31281
18.136,0.24609,0.30401
18.144,0.24023,0.29619
18.152,0.25586,0.28739
18.16,0.29102,0.27859
18.168,0.30078,0.27077
18.176,0.30469,0.26295
18.184,0.33984,0.25611
18.192,0.36523,0.25024
18.2,0.37109,0.24829
18.208,0.33594,0.25024
18.216,0.31445,0.25513
18.224,0.26953,0.26491
18.232,0.29492,0.27957
18.24,0.26953,0.3001
18.248,0.23438,0.32454
18.256,0.19531,0.35191
18.264,0.17578,0.38025
18.272,0.16992,0.40762
18.28,0.16602,0.43402
18.288,0.16016,0.45846
18.296,0.15625,0.47898
18.304,0.15039,0.49658
18.312,0.15625,0.51026
18.32,0.15039,0.52004
18.328,0.15625,0.52884
18.336,0.16016,0.53568
18.344,0.17578,0.54252
18.352,0.26562,0.54741
18.36,0.40039,0.55034
18.368,0.48438,0.55132
18.376,0.5293,0.55034
18.384,0.21094,0.54936
18.392,0.03125,0.54643
18.4,0.12109,0.5435
18.408,0.14453,0.53763
18.416,0.17578,0.53177
18.424,0.17969,0.5259
18.432,0.17969,0.51711
18.44,0.18945,0.50635
18.448,0.19531,0.49462
18.456,0.18945,0.48192
18.464,0.20117,0.46823
18.472,0.20508,0.45259
18.48,0.20508,0.43793
18.488,0.21484,0.42424
18.496,0.2207,0.41056
18.504,0.23047,0.39883
18.512,0.23047,0.38905
18.52,0.23438,0.38123
18.528,0.24609,0.37341
18.536,0.25,0.36657
18.544,0.25586,0.35973
18.552,0.25977,0.35484
18.56,0.25977,0.34995
18.568,0.26953,0.34506
18.576,0.26953,0.34115
18.584,0.27539,0.33822
18.592,0.26562,0.33333
18.6,0.25586,0.32942
18.608,0.23438,0.32551
18.616,0.2207,0.32258
18.624,0.20117,0.32063
18.632,0.17578,0.31769
18.64,0.16016,0.31378
18.648,0.15625,0.31085
18.656,0.15039,0.3089
18.664,0.16016,0.30596
18.672,0.17969,0.30401
18.68,0.19531,0.30205
18.688,0.20117,0.29912
18.696,0.20508,0.29717
18.704,0.20508,0.29423
18.712,0.20508,0.29228
18.72,0.21094,0.2913
18.728,0.21484,0.28935
18.736,0.21484,0.28739
18.744,0.21484,0.28641
18.752,0.2207,0.28446
18.76,0.21484,0.28348
18.768,0.2207,0.2825
18.776,0.21484,0.28055
18.784,0.2207,0.27957
18.792,0.22461,0.27761
18.8,0.23047,0.27664
18.808,0.2207,0.27468
18.816,0.23438,0.27468
18.824,0.26953,0.27273
18.832,0.30078,0.27175
18.84,0.30078,0.26979
18.848,0.32422,0.26882
18.856,0.35547,0.26979
18.864,0.375,0.27273
18.872,0.34961,0.28055
18.88,0.33008,0.29228
18.888,0.2793,0.30987
18.896,0.27539,0.33236
18.904,0.29102,0.3607
18.912,0.25,0.38905
18.92,0.20117,0.4174
18.928,0.17578,0.45064
18.936,0.16016,0.4868
18.944,0.16016,0.52297
18.952,0.15039,0.55718
18.96,0.14062,0.59042
18.968,0.14453,0.61975
18.976,0.14453,0.64712
18.984,0.15625,0.67155
18.992,0.15625,0.69306
19,0.15625,0.71163
19.008,0.16016,0.72532
19.016,0.21094,0.73607
19.024,0.3457,0.7478
19.032,0.44531,0.75855
19.04,0.50586,0.76735
19.048,0.33008,0.77419
19.056,0.019531,0.7781
19.064,0.080078,0.77908
19.072,0.13477,0.77517
19.08,0.16602,0.76735
19.088,0.17969,0.7566
19.096,0.18945,0.74194
19.104,0.19531,0.7263
19.112,0.20117,0.70968
19.12,0.19531,0.69306
19.128,0.20508,0.67449
19.136,0.21094,0.65591
19.144,0.21484,0.63636
19.152,0.2207,0.61779
19.16,0.22461,0.6002
19.168,0.23047,0.58358
19.176,0.23438,0.56794
19.184,0.24609,0.55425
19.192,0.25,0.54252
19.2,0.25586,0.53177
19.208,0.25586,0.52297
19.216,0.26562,0.51417
19.224,0.26953,0.50635
19.232,0.27539,0.49756
19.24,0.27539,0.48974
19.248,0.27539,0.47996
19.256,0.26953,0.47116
19.264,0.25977,0.46139
19.272,0.24609,0.45161
19.28,0.23047,0.44184
19.288,0.20508,0.43109
19.296,0.18945,0.42131
19.304,0.16602,0.41056
19.312,0.16016,0.40078
19.32,0.16016,0.39296
19.328,0.16016,0.38319
19.336,0.17578,0.37341
19.344,0.18945,0.36364
19.352,0.19531,0.35386
19.36,0.20508,0.34506
19.368,0.20508,0.33431
19.376,0.21484,0.32454
19.384,0.2207,0.31769
19.392,0.21484,0.30987
19.4,0.2207,0.30205
19.408,0.21484,0.29619
19.416,0.2207,0.2913
19.424,0.21484,0.28543
19.432,0.21484,0.27957
19.44,0.2207,0.2737
19.448,0.22461,0.26784
19.456,0.2207,0.26197
19.464,0.2207,0.25611
19.472,0.2207,0.25122
19.48,0.22461,0.24731
19.488,0.25,0.2434
19.496,0.28516,0.24047
19.504,0.29492,0.23656
19.512,0.30469,0.23363
19.52,0.33984,0.23851
19.528,0.35938,0.24633
19.536,0.36523,0.25318
19.544,0.32422,0.26197
19.552,0.28516,0.27566
19.56,0.25977,0.29326
19.568,0.2793,0.31574
19.576,0.24609,0.34213
19.584,0.20508,0.37146
19.592,0.17578,0.4086
19.6,0.16016,0.44282
19.608,0.16016,0.46237
19.616,0.15039,0.48094
19.624,0.14062,0.50147
19.632,0.14453,0.52004
19.64,0.14062,0.53763
19.648,0.15039,0.5523
19.656,0.15039,0.56403
19.664,0.16016,0.5738
19.672,0.16016,0.58162
19.68,0.19531,0.58651
19.688,0.31445,0.5914
19.696,0.42969,0.59433
19.704,0.5,0.59629
19.712,0.41016,0.59531
19.72,0.070312,0.59335
19.728,0.019531,0.58944
19.736,0.13477,0.58651
19.744,0.16016,0.5826
19.752,0.18555,0.57576
19.76,0.19531,0.56794
19.768,0.20117,0.55914
19.776,0.20508,0.54839
19.784,0.20508,0.53568
19.792,0.21094,0.52297
19.8,0.21484,0.50929
19.808,0.2207,0.49756
19.816,0.22461,0.48583
19.824,0.22461,0.4741
19.832,0.23047,0.46237
19.84,0.23438,0.45161
19.848,0.24609,0.43988
19.856,0.25,0.42815
19.864,0.25586,0.42033
19.872,0.26562,0.41544
19.88,0.27539,0.40958
19.888,0.27539,0.40469
19.896,0.2793,0.40078
19.904,0.2793,0.39785
19.912,0.2793,0.39589
19.92,0.2793,0.39492
19.928,0.27539,0.39394
19.936,0.25586,0.39394
19.944,0.23438,0.39492
19.952,0.21484,0.39687
19.96,0.18945,0.3998
19.968,0.17578,0.40665
19.976,0.16602,0.41544
19.984,0.16016,0.42131
19.992,0.16602,0.42522
20,0.18555,0.43011
20.008,0.19531,0.43402
20.016,0.21094,0.43597
20.024,0.21484,0.435
20.032,0.2207,0.43109
20.04,0.21484,0.42522
20.048,0.22461,0.41935
20.056,0.2207,0.41251
20.064,0.22461,0.40371
20.072,0.2207,0.39492
20.08,0.22461,0.38319
20.088,0.22461,0.37146
20.096,0.23047,0.36168
20.104,0.23047,0.35484
20.112,0.23047,0.34995
20.12,0.23047,0.34604
20.128,0.23047,0.34311
20.136,0.23047,0.3392
20.144,0.23047,0.33627
20.152,0.23438,0.33529
20.16,0.26953,0.33333
20.168,0.30078,0.3304
20.176,0.30469,0.32942
20.184,0.32422,0.32942
20.192,0.36523,0.33138
20.2,0.38477,0.33529
20.208,0.39062,0.34311
20.216,0.34961,0.35582
20.224,0.30469,0.37341
20.232,0.2793,0.39589
20.24,0.30078,0.42033
20.248,0.26562,0.4477
20.256,0.21484,0.47507
20.264,0.17969,0.4956
20.272,0.16992,0.51711
20.28,0.16992,0.5435
20.288,0.16016,0.56403
20.296,0.16016,0.57967
20.304,0.15039,0.59042
20.312,0.15625,0.59726
20.32,0.15625,0.60313
20.328,0.15039,0.60704
20.336,0.15039,0.60997
20.344,0.16016,0.61095
20.352,0.19531,0.61095
20.36,0.32031,0.60997
20.368,0.42969,0.60704
20.376,0.51562,0.60313
20.384,0.41016,0.59726
20.392,0.076172,0.5914
20.4,0.041016,0.58358
20.408,0.15625,0.57576
20.416,0.16992,0.56696
20.424,0.17969,0.55621
20.432,0.18555,0.5435
20.44,0.17969,0.53079
20.448,0.20117,0.51613
20.456,0.20508,0.50147
20.464,0.21094,0.4868
20.472,0.21094,0.47312
20.48,0.21484,0.45943
20.488,0.21484,0.4477
20.496,0.22461,0.43597
20.504,0.2207,0.42717
20.512,0.23047,0.41935
20.52,0.23047,0.41251
20.528,0.23438,0.40567
20.536,0.23438,0.39883
20.544,0.24609,0.39296
20.552,0.24609,0.38807
20.56,0.25586,0.38221
20.568,0.26953,0.37732
20.576,0.27539,0.37243
20.584,0.27539,0.36852
20.592,0.27539,0.36461
20.6,0.25977,0.36168
20.608,0.25586,0.35973
20.616,0.23047,0.35679
20.624,0.20508,0.35386
20.632,0.17969,0.34995
20.64,0.16992,0.34702
20.648,0.16016,0.34409
20.656,0.15625,0.34115
20.664,0.16602,0.33822
20.672,0.17578,0.33627
20.68,0.18945,0.33333
20.688,0.20508,0.33138
20.696,0.2207,0.32942
20.704,0.21484,0.32845
20.712,0.2207,0.32649
20.72,0.2207,0.32454
20.728,0.22461,0.32258
20.736,0.22461,0.31965
20.744,0.23047,0.31769
20.752,0.22461,0.31574
20.76,0.23047,0.31378
20.768,0.23047,0.31183
20.776,0.23438,0.30987
20.784,0.23047,0.30694
20.792,0.23438,0.30499
20.8,0.24023,0.30401
20.808,0.23047,0.30303
20.816,0.24023,0.30108
20.824,0.25586,0.3001
20.832,0.30078,0.29814
20.84,0.30078,0.29717
20.848,0.31445,0.29619
20.856,0.3457,0.29717
20.864,0.375,0.3001
20.872,0.38086,0.30694
20.88,0.35938,0.31867
20.888,0.33008,0.33529
20.896,0.29102,0.35386
20.904,0.30078,0.37341
20.912,0.28516,0.39883
20.92,0.23438,0.42815
20.928,0.20117,0.45846
20.936,0.17969,0.48974
20.944,0.17578,0.51906
20.952,0.16602,0.54741
20.96,0.16016,0.5738
20.968,0.16016,0.59726
20.976,0.16016,0.61975
20.984,0.16602,0.6393
20.992,0.16016,0.65591
21,0.16016,0.66862
21.008,0.16992,0.6784
21.016,0.18945,0.68915
21.024,0.2793,0.69795
21.032,0.42578,0.70479
21.04,0.5293,0.71065
21.048,0.58008,0.71359
21.056,0.18945,0.71554
21.064,0.095703,0.71652
21.072,0.18945,0.71554
21.08,0.19531,0.71163
21.088,0.20508,0.70674
21.096,0.20508,0.6999
21.104,0.20508,0.69208
21.112,0.20508,0.68133
21.12,0.20508,0.6696
21.128,0.21094,0.65689
21.136,0.21484,0.64223
21.144,0.2207,0.62757
21.152,0.22461,0.6129
21.16,0.23047,0.59726
21.168,0.23047,0.5826
21.176,0.23047,0.56891
21.184,0.24023,0.55621
21.192,0.24609,0.5435
21.2,0.25586,0.53275
21.208,0.25977,0.52297
21.216,0.26953,0.51222
21.224,0.27539,0.50147
21.232,0.27539,0.48974
21.24,0.27539,0.47898
21.248,0.27539,0.46628
21.256,0.26953,0.45455
21.264,0.27539,0.44379
21.272,0.24609,0.43206
21.28,0.23438,0.42131
21.288,0.21094,0.40958
21.296,0.18945,0.3998
21.304,0.16992,0.39101
21.312,0.16602,0.38123
21.32,0.15625,0.37146
21.328,0.16602,0.36168
21.336,0.17969,0.35191
21.344,0.19531,0.34311
21.352,0.20508,0.33431
21.36,0.2207,0.32551
21.368,0.22461,0.31769
21.376,0.23047,0.30987
21.384,0.22461,0.30205
21.392,0.22461,0.29521
21.4,0.23047,0.29032
21.408,0.22461,0.28543
21.416,0.23047,0.27957
21.424,0.23047,0.27468
21.432,0.23438,0.26979
21.44,0.23047,0.26491
21.448,0.24023,0.26002
21.456,0.24023,0.25611
21.464,0.24609,0.2522
21.472,0.24609,0.24829
21.48,0.25,0.24438
21.488,0.25586,0.24047
21.496,0.29102,0.23851
21.504,0.30078,0.23656
21.512,0.30078,0.23363
21.52,0.33008,0.23265
21.528,0.36523,0.23265
21.536,0.37109,0.23656
21.544,0.3457,0.2434
21.552,0.32031,0.25611
21.56,0.27539,0.27957
21.568,0.29102,0.30987
21.576,0.27539,0.34018
21.584,0.24023,0.37146
21.592,0.20117,0.40274
21.6,0.17969,0.43011
21.608,0.17578,0.45357
21.616,0.16992,0.47703
21.624,0.16992,0.49951
21.632,0.16992,0.52004
21.64,0.16992,0.53666
21.648,0.16602,0.55132
21.656,0.16992,0.56207
21.664,0.17578,0.56989
21.672,0.16992,0.57674
21.68,0.18945,0.58065
21.688,0.26953,0.58358
21.696,0.4043,0.58456
21.704,0.50586,0.58358
21.712,0.56445,0.5826
21.72,0.25586,0.57967
21.728,0.070312,0.57674
21.736,0.15039,0.57185
21.744,0.16992,0.56598
21.752,0.18945,0.55816
21.76,0.20508,0.54936
21.768,0.20508,0.53861
21.776,0.21094,0.52688
21.784,0.21484,0.51417
21.792,0.2207,0.50147
21.8,0.22461,0.48876
21.808,0.22461,0.47801
21.816,0.23047,0.4653
21.824,0.23047,0.45357
21.832,0.24023,0.44184
21.84,0.25,0.43109
21.848,0.25586,0.42131
21.856,0.25586,0.41251
21.864,0.25977,0.40567
21.872,0.25977,0.3998
21.88,0.27539,0.39394
21.888,0.27539,0.38905
21.896,0.29102,0.38612
21.904,0.29102,0.38221
21.912,0.29492,0.37928
21.92,0.29492,0.37537
21.928,0.29102,0.37146
21.936,0.27539,0.36755
21.944,0.25586,0.36364
21.952,0.23438,0.35973
21.96,0.21484,0.35679
21.968,0.18945,0.35386
21.976,0.17578,0.35191
21.984,0.16602,0.35093
21.992,0.16992,0.35093
22,0.17969,0.35191
22.008,0.19531,0.35386
22.016,0.20508,0.35679
22.024,0.21484,0.35973
22.032,0.23047,0.36266
22.04,0.23047,0.36657
22.048,0.23047,0.37048
22.056,0.23047,0.37634
22.064,0.23047,0.38221
22.072,0.23047,0.38807
22.08,0.23438,0.39492
22.088,0.23438,0.3998
22.096,0.24609,0.40469
22.104,0.24609,0.40762
22.112,0.25,0.4086
22.12,0.25586,0.40762
22.128,0.25,0.40469
22.136,0.24609,0.3998
22.144,0.25,0.39394
22.152,0.24609,0.38612
22.16,0.27539,0.3783
22.168,0.30469,0.3695
22.176,0.31445,0.36266
22.184,0.32422,0.35679
22.192,0.36523,0.35386
22.2,0.39062,0.35386
22.208,0.375,0.35875
22.216,0.35547,0.36852
22.224,0.31055,0.38319
22.232,0.28516,0.40469
22.24,0.30078,0.43109
22.248,0.27539,0.46041
22.256,0.22461,0.49169
22.264,0.20117,0.52297
22.272,0.17969,0.5523
22.28,0.17578,0.57967
22.288,0.16602,0.60313
22.296,0.16992,0.62072
22.304,0.16016,0.63343
22.312,0.16016,0.64516
22.32,0.16016,0.65396
22.328,0.16602,0.6608
22.336,0.16992,0.66471
22.344,0.17969,0.66667
22.352,0.21484,0.66764
22.36,0.34961,0.66667
22.368,0.44922,0.66373
22.376,0.5293,0.65982
22.384,0.41016,0.65396
22.392,0.076172,0.64712
22.4,0.041016,0.6393
22.408,0.16016,0.6305
22.416,0.17578,0.61975
22.424,0.20117,0.60802
22.432,0.20508,0.59433
22.44,0.20117,0.57967
22.448,0.21094,0.56403
22.456,0.2207,0.54741
22.464,0.22461,0.52981
22.472,0.2207,0.51222
22.48,0.23047,0.4956
22.488,0.23047,0.47996
22.496,0.23438,0.46628
22.504,0.24609,0.45552
22.512,0.25,0.44379
22.52,0.25,0.43304
22.528,0.25586,0.42326
22.536,0.25977,0.41447
22.544,0.26953,0.40665
22.552,0.27539,0.3998
22.56,0.28516,0.39296
22.568,0.29102,0.3871
22.576,0.28516,0.38123
22.584,0.30078,0.37634
22.592,0.29492,0.37243
22.6,0.27539,0.3695
22.608,0.26562,0.36559
22.616,0.24609,0.36168
22.624,0.22461,0.35777
22.632,0.20117,0.35386
22.64,0.17969,0.34995
22.648,0.16992,0.34702
22.656,0.16602,0.34311
22.664,0.17969,0.34018
22.672,0.18945,0.33724
22.68,0.20508,0.33431
22.688,0.21484,0.33138
22.696,0.22461,0.3304
22.704,0.22461,0.32942
22.712,0.23047,0.32747
22.72,0.23047,0.32551
22.728,0.23047,0.32356
22.736,0.23047,0.3216
22.744,0.23047,0.32063
22.752,0.23438,0.31965
22.76,0.24609,0.31769
22.768,0.23438,0.31672
22.776,0.24023,0.31574
22.784,0.24609,0.31476
22.792,0.24023,0.31378
22.8,0.25,0.31378
22.808,0.24609,0.31281
22.816,0.24609,0.31183
22.824,0.25977,0.30987
22.832,0.30078,0.30792
22.84,0.30469,0.30694
22.848,0.31055,0.30596
22.856,0.34961,0.30596
22.864,0.375,0.30987
22.872,0.38086,0.31769
22.88,0.34961,0.32942
22.888,0.32422,0.34702
22.896,0.28516,0.36657
22.904,0.30078,0.38807
22.912,0.2793,0.41544
22.92,0.23438,0.44575
22.928,0.20117,0.47605
22.936,0.17969,0.50635
22.944,0.17969,0.5347
22.952,0.16992,0.55914
22.96,0.16016,0.58065
22.968,0.16016,0.59922
22.976,0.16016,0.61486
22.984,0.16016,0.62854
22.992,0.16016,0.63734
23,0.16016,0.64614
23.008,0.16602,0.65494
23.016,0.18555,0.66471
23.024,0.2793,0.67449
23.032,0.41602,0.68426
23.04,0.49414,0.69306
23.048,0.51953,0.70088
23.056,0.15039,0.70772
23.064,0.03125,0.71163
23.072,0.13477,0.71359
23.08,0.16016,0.71261
23.088,0.18945,0.7087
23.096,0.20508,0.70283
23.104,0.20117,0.69501
23.112,0.20508,0.68622
23.12,0.20508,0.67546
23.128,0.21484,0.66569
23.136,0.21484,0.65494
23.144,0.2207,0.64418
23.152,0.22461,0.63343
23.16,0.23047,0.62366
23.168,0.23047,0.61388
23.176,0.23438,0.60411
23.184,0.24609,0.59531
23.192,0.25586,0.58651
23.2,0.25977,0.57869
23.208,0.26953,0.57087
23.216,0.27539,0.56305
23.224,0.2793,0.55621
23.232,0.28516,0.54839
23.24,0.29102,0.54057
23.248,0.29492,0.53275
23.256,0.29102,0.52493
23.264,0.2793,0.51711
23.272,0.26562,0.50831
23.28,0.25,0.50049
23.288,0.23047,0.49169
23.296,0.21094,0.48387
23.304,0.17969,0.47703
23.312,0.16602,0.46823
23.32,0.16016,0.45943
23.328,0.16602,0.45064
23.336,0.17969,0.43988
23.344,0.20117,0.43011
23.352,0.20508,0.41935
23.36,0.21094,0.40958
23.368,0.21484,0.3998
23.376,0.21484,0.39003
23.384,0.21484,0.38123
23.392,0.22461,0.37341
23.4,0.22461,0.36657
23.408,0.22461,0.35973
23.416,0.23047,0.35191
23.424,0.22461,0.34409
23.432,0.22461,0.33627
23.44,0.23047,0.32845
23.448,0.23047,0.3216
23.456,0.22461,0.31476
23.464,0.23047,0.30792
23.472,0.22461,0.30108
23.48,0.23047,0.29521
23.488,0.24023,0.28935
23.496,0.26953,0.28543
23.504,0.29492,0.2825
23.512,0.30078,0.27957
23.52,0.32031,0.27664
23.528,0.35938,0.27664
23.536,0.37109,0.27957
23.544,0.34961,0.28641
23.552,0.32422,0.29814
23.56,0.2793,0.31574
23.568,0.26953,0.33822
23.576,0.28516,0.36461
23.584,0.24023,0.39394
23.592,0.20117,0.41935
23.6,0.17578,0.44379
23.608,0.16602,0.47116
23.616,0.16016,0.49951
23.624,0.15625,0.52493
23.632,0.15625,0.54741
23.64,0.15625,0.56598
23.648,0.16016,0.58162
23.656,0.15625,0.59335
23.664,0.16016,0.60313
23.672,0.15625,0.60997
23.68,0.16602,0.61584
23.688,0.21484,0.61877
23.696,0.35547,0.61975
23.704,0.44922,0.61877
23.712,0.51953,0.61779
23.72,0.32031,0.61486
23.728,0.03125,0.61095
23.736,0.095703,0.60606
23.744,0.15039,0.59922
23.752,0.17578,0.5914
23.76,0.18945,0.58162
23.768,0.18555,0.56989
23.776,0.19531,0.55718
23.784,0.20117,0.5435
23.792,0.20508,0.52981
23.8,0.20508,0.51711
23.808,0.21094,0.50342
23.816,0.21094,0.48876
23.824,0.21484,0.47507
23.832,0.22461,0.46139
23.84,0.23047,0.44966
23.848,0.23438,0.43891
23.856,0.23438,0.42913
23.864,0.24609,0.42033
23.872,0.25,0.41251
23.88,0.25977,0.40567
23.888,0.26562,0.39883
23.896,0.26953,0.39394
23.904,0.27539,0.39003
23.912,0.2793,0.38514
23.92,0.27539,0.38123
23.928,0.27539,0.37732
23.936,0.25977,0.37341
23.944,0.25586,0.36852
23.952,0.23047,0.36461
23.96,0.21094,0.3607
23.968,0.18555,0.35777
23.976,0.16602,0.35386
23.984,0.15039,0.34995
23.992,0.15625,0.34702
24,0.15625,0.34506
24.008,0.16992,0.34213
24.016,0.17969,0.3392
24.024,0.19531,0.33627
24.032,0.20508,0.33236
24.04,0.21094,0.32942
24.048,0.21484,0.32649
24.056,0.21094,0.32454
24.064,0.21484,0.32258
24.072,0.21484,0.31965
24.08,0.2207,0.31769
24.088,0.21484,0.31476
24.096,0.23047,0.31281
24.104,0.23047,0.31183
24.112,0.23047,0.30987
24.12,0.2207,0.30792
24.128,0.22461,0.30596
24.136,0.2207,0.30401
24.144,0.23047,0.30205
24.152,0.22461,0.29912
24.16,0.23047,0.29717
24.168,0.26953,0.29521
24.176,0.29492,0.29326
24.184,0.30078,0.29228
24.192,0.32422,0.29423
24.2,0.35547,0.29814
24.208,0.37109,0.30499
24.216,0.3457,0.31769
24.224,0.32031,0.33529
24.232,0.2793,0.35875
24.24,0.30078,0.3871
24.248,0.29102,0.41935
24.256,0.25586,0.45357
24.264,0.20508,0.48778
24.272,0.17969,0.52102
24.28,0.17969,0.55132
24.288,0.17578,0.57478
24.296,0.16602,0.59335
24.304,0.16016,0.61095
24.312,0.15625,0.62659
24.32,0.14453,0.6393
24.328,0.15625,0.65005
24.336,0.15625,0.65787
24.344,0.16016,0.66373
24.352,0.17969,0.66764
24.36,0.25977,0.66862
24.368,0.38086,0.6696
24.376,0.48438,0.66764
24.384,0.54492,0.66471
24.392,0.26953,0.65982
24.4,0.064453,0.65396
24.408,0.15039,0.64614
24.416,0.16602,0.63832
24.424,0.17969,0.62757
24.432,0.17969,0.61584
24.44,0.17969,0.60313
24.448,0.18555,0.58847
24.456,0.18555,0.5738
24.464,0.18555,0.55718
24.472,0.18555,0.54154
24.48,0.19531,0.52493
24.488,0.20117,0.51124
24.496,0.20508,0.49853
24.504,0.21094,0.48583
24.512,0.21484,0.4741
24.52,0.2207,0.46237
24.528,0.23438,0.45259
24.536,0.23047,0.44379
24.544,0.25,0.43597
24.552,0.25586,0.42913
24.56,0.25586,0.42229
24.568,0.25586,0.41544
24.576,0.26953,0.4086
24.584,0.26953,0.40274
24.592,0.26953,0.39785
24.6,0.26562,0.39296
24.608,0.25,0.38905
24.616,0.23047,0.38416
24.624,0.20508,0.38123
24.632,0.18555,0.37928
24.64,0.16602,0.3783
24.648,0.15625,0.37928
24.656,0.14453,0.38123
24.664,0.15039,0.38612
24.672,0.16016,0.39101
24.68,0.17969,0.39785
24.688,0.18945,0.40371
24.696,0.21094,0.41056
24.704,0.21484,0.41642
24.712,0.22461,0.42229
24.72,0.21484,0.42913
24.728,0.22461,0.435
24.736,0.22461,0.43988
24.744,0.22461,0.44575
24.752,0.2207,0.45064
24.76,0.22461,0.45552
24.768,0.22461,0.45943
24.776,0.22461,0.46237
24.784,0.22461,0.46334
24.792,0.23047,0.46334
24.8,0.23047,0.46041
24.808,0.23047,0.45552
24.816,0.23047,0.4477
24.824,0.23047,0.43793
24.832,0.26562,0.4262
24.84,0.30078,0.41447
24.848,0.29102,0.40274
24.856,0.31055,0.39198
24.864,0.34961,0.38319
24.872,0.37109,0.37928
24.88,0.36523,0.37928
24.888,0.33984,0.38416
24.896,0.29492,0.39394
24.904,0.2793,0.41056
24.912,0.30078,0.43304
24.92,0.25586,0.46139
24.928,0.2207,0.49169
24.936,0.18555,0.52395
24.944,0.17578,0.55523
24.952,0.16602,0.58358
24.96,0.16602,0.60899
24.968,0.16016,0.62952
24.976,0.16016,0.64614
24.984,0.16016,0.65885
24.992,0.16016,0.66667
25,0.16016,0.6696
25.008,0.16016,0.67155
25.016,0.16602,0.67155
25.024,0.21094,0.6696
25.032,0.33008,0.66569
25.04,0.44922,0.65982
25.048,0.57422,0.652
25.056,0.45508,0.64321
25.064,0.12109,0.63245
25.072,0.095703,0.62072
25.08,0.18555,0.60704
25.088,0.16992,0.59335
25.096,0.17969,0.57967
25.104,0.17578,0.56305
25.112,0.16992,0.54448
25.12,0.16992,0.5259
25.128,0.17969,0.50538
25.136,0.17969,0.48485
25.144,0.18945,0.46334
25.152,0.18555,0.44379
25.16,0.18945,0.42522
25.168,0.18945,0.40762
25.176,0.20117,0.39101
25.184,0.20508,0.37732
25.192,0.21094,0.36559
25.2,0.2207,0.35679
25.208,0.22461,0.348
25.216,0.23047,0.34018
25.224,0.23438,0.33236
25.232,0.23438,0.32551
25.24,0.24023,0.31867
25.248,0.24609,0.31281
25.256,0.24609,0.30694
25.264,0.24023,0.30108
25.272,0.23047,0.29521
25.28,0.2207,0.28935
25.288,0.20508,0.28641
25.296,0.17969,0.28348
25.304,0.16016,0.28055
25.312,0.14453,0.27761
25.32,0.13477,0.27468
25.328,0.13477,0.27077
25.336,0.15039,0.26784
25.344,0.16992,0.26491
25.352,0.17969,0.26197
25.36,0.20117,0.26002
25.368,0.20508,0.25709
25.376,0.21094,0.25513
25.384,0.21484,0.25318
25.392,0.2207,0.2522
25.4,0.22461,0.2522
25.408,0.23047,0.25122
25.416,0.22461,0.24927
25.424,0.23047,0.24829
25.432,0.23047,0.24633
25.44,0.23438,0.24536
25.448,0.23438,0.2434
25.456,0.23047,0.24242
25.464,0.24609,0.24145
25.472,0.24023,0.24047
25.48,0.24609,0.24047
25.488,0.23438,0.24047
25.496,0.25977,0.24047
25.504,0.29492,0.24047
25.512,0.30469,0.23949
25.52,0.30078,0.23949
25.528,0.34961,0.24047
25.536,0.375,0.2434
25.544,0.38477,0.25122
25.552,0.33984,0.26295
25.56,0.31445,0.27957
25.568,0.27539,0.30303
25.576,0.28516,0.33138
25.584,0.26562,0.36461
25.592,0.22461,0.39492
25.6,0.17969,0.42424
25.608,0.16992,0.45552
25.616,0.16016,0.48778
25.624,0.16016,0.51711
25.632,0.15625,0.54252
25.64,0.15039,0.565
25.648,0.15625,0.5826
25.656,0.15039,0.61388
25.664,0.15625,0.65103
25.672,0.15625,0.67351
25.68,0.16016,0.68622
25.688,0.18945,0.69306
25.696,0.30469,0.69599
25.704,0.42578,0.69697
25.712,0.50586,0.69697
25.72,0.51562,0.69501
25.728,0.095703,0.6911
25.736,0.019531,0.68622
25.744,0.13477,0.67937
25.752,0.15625,0.67058
25.76,0.18555,0.65982
25.768,0.18555,0.64809
25.776,0.18945,0.63343
25.784,0.18945,0.61681
25.792,0.20117,0.60117
25.8,0.20117,0.58553
25.808,0.21094,0.56891
25.816,0.21484,0.55132
25.824,0.2207,0.53372
25.832,0.22461,0.51711
25.84,0.2207,0.50049
25.848,0.23047,0.48583
25.856,0.24023,0.47214
25.864,0.24609,0.46041
25.872,0.24023,0.44966
25.88,0.25586,0.44086
25.888,0.26562,0.43402
25.896,0.27539,0.42913
25.904,0.27539,0.42326
25.912,0.2793,0.4174
25.92,0.2793,0.41251
25.928,0.2793,0.40762
25.936,0.26953,0.40176
25.944,0.25977,0.39687
25.952,0.24609,0.39198
25.96,0.22461,0.3871
25.968,0.20117,0.38123
25.976,0.17969,0.37634
25.984,0.16016,0.37243
25.992,0.16016,0.3695
26,0.16602,0.36755
26.008,0.17969,0.36559
26.016,0.18555,0.36266
26.024,0.20508,0.35973
26.032,0.20508,0.35582
26.04,0.21484,0.35191
26.048,0.2207,0.34897
26.056,0.2207,0.34506
26.064,0.21484,0.34213
26.072,0.21484,0.3392
26.08,0.21484,0.33724
26.088,0.2207,0.33627
26.096,0.22461,0.33431
26.104,0.2207,0.33236
26.112,0.23047,0.3304
26.12,0.23047,0.32845
26.128,0.22461,0.32551
26.136,0.22461,0.32356
26.144,0.23047,0.32063
26.152,0.23047,0.31867
26.16,0.25,0.31672
26.168,0.2793,0.31378
26.176,0.29492,0.31281
26.184,0.30078,0.31183
26.192,0.33984,0.31378
26.2,0.37109,0.31672
26.208,0.38086,0.32356
26.216,0.3457,0.33529
26.224,0.31445,0.35288
26.232,0.27539,0.37732
26.24,0.29492,0.4086
26.248,0.26953,0.44477
26.256,0.22461,0.48387
26.264,0.18555,0.52395
26.272,0.16992,0.56305
26.28,0.16016,0.6002
26.288,0.15625,0.62952
26.296,0.15625,0.65298
26.304,0.15039,0.67644
26.312,0.16016,0.69697
26.32,0.15625,0.71359
26.328,0.15625,0.72727
26.336,0.15039,0.73803
26.344,0.16016,0.74585
26.352,0.17969,0.75171
26.36,0.27539,0.75562
26.368,0.40039,0.75758
26.376,0.48438,0.75855
26.384,0.50586,0.7566
26.392,0.14453,0.75269
26.4,0.025391,0.7478
26.408,0.11523,0.74194
26.416,0.15039,0.73412
26.424,0.17969,0.72434
26.432,0.18555,0.71261
26.44,0.18555,0.69892
26.448,0.19531,0.68426
26.456,0.19531,0.66764
26.464,0.20117,0.65103
26.472,0.20508,0.63245
26.48,0.2207,0.61388
26.488,0.2207,0.59726
26.496,0.2207,0.58162
26.504,0.23047,0.565
26.512,0.23047,0.54936
26.52,0.24023,0.5347
26.528,0.25,0.52102
26.536,0.25586,0.50929
26.544,0.26562,0.49853
26.552,0.26953,0.48974
26.56,0.28516,0.48192
26.568,0.29492,0.4741
26.576,0.27539,0.46725
26.584,0.27539,0.46139
26.592,0.2793,0.4565
26.6,0.26953,0.45161
26.608,0.25977,0.44673
26.616,0.24609,0.44477
26.624,0.23047,0.44477
26.632,0.20117,0.44673
26.64,0.18555,0.45259
26.648,0.16992,0.46041
26.656,0.16602,0.47116
26.664,0.16992,0.48192
26.672,0.17969,0.49267
26.68,0.19531,0.50244
26.688,0.20508,0.50929
26.696,0.21094,0.51515
26.704,0.2207,0.52004
26.712,0.22461,0.52297
26.72,0.2207,0.5259
26.728,0.22461,0.52688
26.736,0.23047,0.52786
26.744,0.23047,0.52688
26.752,0.23047,0.5259
26.76,0.23047,0.52297
26.768,0.23047,0.51906
26.776,0.23047,0.51417
26.784,0.23047,0.50929
26.792,0.23438,0.5044
26.8,0.23438,0.49951
26.808,0.23438,0.4956
26.816,0.23047,0.49169
26.824,0.25,0.48778
26.832,0.2793,0.48583
26.84,0.30469,0.48289
26.848,0.30469,0.48094
26.856,0.33984,0.47996
26.864,0.375,0.47996
26.872,0.39062,0.48387
26.88,0.35547,0.49267
26.888,0.33008,0.50342
26.896,0.2793,0.51711
26.904,0.30078,0.53861
26.912,0.29102,0.565
26.92,0.24609,0.59531
26.928,0.20508,0.62757
26.936,0.17969,0.65982
26.944,0.16992,0.68915
26.952,0.16016,0.71457
26.96,0.16016,0.73705
26.968,0.15625,0.75367
26.976,0.16016,0.7654
26.984,0.16016,0.77224
26.992,0.16016,0.77419
27,0.16016,0.77419
27.008,0.16016,0.77224
27.016,0.17578,0.76735
27.024,0.25,0.76149
27.032,0.39062,0.75367
27.04,0.4707,0.74389
27.048,0.50977,0.73314
27.056,0.2207,0.72141
27.064,0.025391,0.70772
27.072,0.125,0.69208
27.08,0.15625,0.67644
27.088,0.17969,0.6608
27.096,0.19531,0.64418
27.104,0.20117,0.62659
27.112,0.20508,0.60606
27.12,0.20508,0.58456
27.128,0.21484,0.56207
27.136,0.21094,0.53959
27.144,0.22461,0.51711
27.152,0.2207,0.49462
27.16,0.23047,0.47312
27.168,0.23047,0.45357
27.176,0.24609,0.43597
27.184,0.25,0.42131
27.192,0.25586,0.40958
27.2,0.25977,0.39883
27.208,0.26562,0.38807
27.216,0.27539,0.3783
27.224,0.27539,0.37048
27.232,0.2793,0.36266
27.24,0.28516,0.35582
27.248,0.29102,0.34897
27.256,0.29492,0.34311
27.264,0.2793,0.33822
27.272,0.27539,0.33236
27.28,0.25586,0.32845
27.288,0.23047,0.32454
27.296,0.21094,0.32258
27.304,0.18555,0.31965
27.312,0.16992,0.31672
27.32,0.16992,0.31281
27.328,0.17578,0.30987
27.336,0.17969,0.30694
27.344,0.19531,0.30401
27.352,0.20508,0.30108
27.36,0.2207,0.29814
27.368,0.2207,0.29619
27.376,0.2207,0.29423
27.384,0.2207,0.29326
27.392,0.2207,0.29326
27.4,0.22461,0.29228
27.408,0.22461,0.2913
27.416,0.22461,0.29032
27.424,0.23047,0.28935
27.432,0.23047,0.28739
27.44,0.23047,0.28641
27.448,0.23047,0.28446
27.456,0.23047,0.28348
27.464,0.23047,0.28152
27.472,0.23047,0.28055
27.48,0.23438,0.27859
27.488,0.25,0.27761
27.496,0.2793,0.27761
27.504,0.30469,0.27761
27.512,0.31445,0.27664
27.52,0.3457,0.27664
27.528,0.38477,0.27957
27.536,0.39453,0.28446
27.544,0.35938,0.29521
27.552,0.33984,0.31183
27.56,0.29102,0.33529
27.568,0.30078,0.36559
27.576,0.28516,0.40078
27.584,0.24609,0.43402
27.592,0.20117,0.46628
27.6,0.17969,0.50342
27.608,0.17969,0.54057
27.616,0.16016,0.57576
27.624,0.16016,0.60802
27.632,0.15625,0.63539
27.64,0.16016,0.65885
27.648,0.15039,0.6784
27.656,0.16016,0.69306
27.664,0.15625,0.70577
27.672,0.16016,0.71457
27.68,0.18555,0.72043
27.688,0.26562,0.72434
27.696,0.39453,0.72532
27.704,0.47461,0.7175
27.712,0.52539,0.70577
27.72,0.23047,0.69795
27.728,0.041016,0.6911
27.736,0.13477,0.68328
27.744,0.16016,0.67546
27.752,0.18555,0.66569
27.76,0.20508,0.65396
27.768,0.20508,0.64027
27.776,0.20508,0.62561
27.784,0.21094,0.61193
27.792,0.21484,0.59726
27.8,0.21094,0.58065
27.808,0.2207,0.56305
27.816,0.2207,0.54545
27.824,0.23047,0.52884
27.832,0.23047,0.51222
27.84,0.24023,0.49756
27.848,0.24609,0.48485
27.856,0.25586,0.47312
27.864,0.25586,0.46237
27.872,0.25977,0.45357
27.88,0.26562,0.44477
27.888,0.27539,0.43793
27.896,0.27539,0.43206
27.904,0.27539,0.4262
27.912,0.2793,0.42033
27.92,0.2793,0.41447
27.928,0.27539,0.40958
27.936,0.25977,0.40371
27.944,0.24609,0.39785
27.952,0.22461,0.39198
27.96,0.20508,0.3871
27.968,0.17969,0.38123
27.976,0.16602,0.37634
27.984,0.16016,0.37243
27.992,0.16016,0.36852
28,0.17578,0.36461
28.008,0.18555,0.3607
28.016,0.18945,0.35582
28.024,0.20508,0.35191
28.032,0.20508,0.348
28.04,0.21094,0.34506
28.048,0.21094,0.34115
28.056,0.2207,0.33822
28.064,0.2207,0.33529
28.072,0.22461,0.33138
28.08,0.22461,0.32845
28.088,0.22461,0.32649
28.096,0.2207,0.32454
28.104,0.22461,0.3216
28.112,0.23047,0.31867
28.12,0.22461,0.31672
28.128,0.23047,0.31476
28.136,0.23047,0.31281
28.144,0.23438,0.30987
28.152,0.26562,0.30694
28.16,0.29492,0.30401
28.168,0.29492,0.30108
28.176,0.32031,0.29814
28.184,0.35547,0.29717
28.192,0.37109,0.29814
28.2,0.34961,0.30108
28.208,0.33594,0.3089
28.216,0.29102,0.32258
28.224,0.2793,0.34213
28.232,0.29492,0.36755
28.24,0.25586,0.39883
28.248,0.20508,0.435
28.256,0.17969,0.47214
28.264,0.17578,0.51026
28.272,0.16992,0.54643
28.28,0.16016,0.57576
28.288,0.16016,0.59922
28.296,0.15625,0.62268
28.304,0.16016,0.64418
28.312,0.16016,0.66178
28.32,0.16016,0.67644
28.328,0.16016,0.68719
28.336,0.16992,0.69599
28.344,0.21484,0.70186
28.352,0.34961,0.70479
28.36,0.46484,0.70674
28.368,0.56055,0.70772
28.376,0.35938,0.70577
28.384,0.076172,0.70186
28.392,0.15039,0.69697
28.4,0.16992,0.69013
28.408,0.16602,0.68231
28.416,0.17969,0.67351
28.424,0.17969,0.66178
28.432,0.17969,0.64907
28.44,0.20117,0.63441
28.448,0.20117,0.61779
28.456,0.20508,0.60117
28.464,0.20508,0.5826
28.472,0.20508,0.56403
28.48,0.21094,0.54839
28.488,0.2207,0.53372
28.496,0.2207,0.51906
28.504,0.23047,0.5044
28.512,0.23438,0.48974
28.52,0.24023,0.47703
28.528,0.25,0.46628
28.536,0.25586,0.4565
28.544,0.25977,0.4477
28.552,0.25586,0.43988
28.56,0.27539,0.43206
28.568,0.26953,0.42424
28.576,0.26562,0.41642
28.584,0.25977,0.41056
28.592,0.25586,0.40567
28.6,0.23047,0.3998
28.608,0.21094,0.39296
28.616,0.18555,0.3871
28.624,0.16992,0.38221
28.632,0.15039,0.37732
28.64,0.14453,0.37243
28.648,0.15625,0.36755
28.656,0.16602,0.36266
28.664,0.17969,0.35875
28.672,0.20117,0.35386
28.68,0.21094,0.34995
28.688,0.2207,0.34702
28.696,0.22461,0.34311
28.704,0.23047,0.3392
28.712,0.23047,0.33529
28.72,0.22461,0.33138
28.728,0.23047,0.32747
28.736,0.23438,0.32356
28.744,0.24609,0.32063
28.752,0.23438,0.31769
28.76,0.24609,0.31476
28.768,0.24609,0.31183
28.776,0.25,0.3089
28.784,0.25,0.30596
28.792,0.25586,0.30401
28.8,0.25,0.30205
28.808,0.29492,0.29814
28.816,0.31055,0.29521
28.824,0.31445,0.29228
28.832,0.33984,0.28837
28.84,0.38086,0.28641
28.848,0.39062,0.28543
28.856,0.37109,0.28739
28.864,0.3457,0.29423
28.872,0.30078,0.30694
28.88,0.31055,0.3216
28.888,0.29492,0.34115
28.896,0.26562,0.36755
28.904,0.22461,0.3998
28.912,0.18945,0.43597
28.92,0.18555,0.47312
28.928,0.17969,0.50929
28.936,0.17969,0.5435
28.944,0.17578,0.57478
28.952,0.16992,0.60117
28.96,0.17578,0.62366
28.968,0.16992,0.64223
28.976,0.17578,0.65689
28.984,0.17969,0.66667
28.992,0.19531,0.67253
29,0.25977,0.6784
29.008,0.39453,0.68133
29.016,0.51953,0.68328
29.024,0.59961,0.68426
29.032,0.32422,0.68231
29.04,0.13086,0.67937
29.048,0.20117,0.67449
29.056,0.20508,0.66764
29.064,0.17969,0.65885
29.072,0.20117,0.64907
29.08,0.19531,0.63832
29.088,0.19531,0.62659
29.096,0.19531,0.6129
29.104,0.20117,0.59824
29.112,0.20508,0.58065
29.12,0.20508,0.56207
29.128,0.21484,0.5435
29.136,0.22461,0.52493
29.144,0.23047,0.50733
29.152,0.23047,0.49071
29.16,0.23438,0.47507
29.168,0.23438,0.46139
29.176,0.25586,0.44966
29.184,0.25586,0.43988
29.192,0.25586,0.43206
29.2,0.25977,0.42424
29.208,0.26953,0.4174
29.216,0.26562,0.41056
29.224,0.26953,0.40371
29.232,0.26562,0.39687
29.24,0.25977,0.39003
29.248,0.24023,0.38416
29.256,0.22461,0.3783
29.264,0.20508,0.37243
29.272,0.18555,0.36755
29.28,0.16602,0.36266
29.288,0.15039,0.35973
29.296,0.14062,0.35582
29.304,0.14453,0.35093
29.312,0.16016,0.34702
29.32,0.18555,0.34213
29.328,0.19531,0.33724
29.336,0.21094,0.33333
29.344,0.21484,0.32845
29.352,0.2207,0.32454
29.36,0.22461,0.32063
29.368,0.22461,0.31672
29.376,0.23047,0.31378
29.384,0.23047,0.31183
29.392,0.23438,0.31085
29.4,0.24023,0.30792
29.408,0.24609,0.30499
29.416,0.25,0.30205
29.424,0.25586,0.29912
29.432,0.25,0.29521
29.44,0.25586,0.29228
29.448,0.25,0.28935
29.456,0.25977,0.28641
29.464,0.29492,0.28348
29.472,0.32031,0.28055
29.48,0.32031,0.27859
29.488,0.3457,0.27761
29.496,0.38086,0.27566
29.504,0.39453,0.27566
29.512,0.375,0.27761
29.52,0.34961,0.28446
29.528,0.30078,0.29619
29.536,0.29492,0.31476
29.544,0.32031,0.3392
29.552,0.27539,0.37048
29.56,0.23047,0.40665
29.568,0.20508,0.44673
29.576,0.19531,0.49071
29.584,0.18555,0.52884
29.592,0.18945,0.56403
29.6,0.17969,0.60313
29.608,0.17969,0.64223
29.616,0.17969,0.68035
29.624,0.17969,0.71652
29.632,0.17969,0.7478
29.64,0.18555,0.77615
29.648,0.19531,0.79961
29.656,0.25977,0.8172
29.664,0.39062,0.83089
29.672,0.48438,0.83969
29.68,0.55469,0.84164
29.688,0.33984,0.83871
29.696,0.070312,0.83382
29.704,0.14453,0.82698
29.712,0.17969,0.81818
29.72,0.19531,0.80841
29.728,0.20508,0.79863
29.736,0.20117,0.7869
29.744,0.21484,0.77517
29.752,0.21094,0.74096
29.76,0.22461,0.69501
29.768,0.2207,0.66373
29.776,0.23047,0.64125
29.784,0.23047,0.62268
29.792,0.23438,0.60411
29.8,0.24023,0.58651
29.808,0.25586,0.56989
29.816,0.25586,0.55327
29.824,0.25977,0.53861
29.832,0.26953,0.52493
29.84,0.27539,0.5132
29.848,0.2793,0.50244
29.856,0.28516,0.49169
29.864,0.29102,0.48094
29.872,0.29492,0.47116
29.88,0.29492,0.46139
29.888,0.30078,0.45259
29.896,0.29102,0.44282
29.904,0.28516,0.43109
29.912,0.26953,0.41935
29.92,0.25586,0.40665
29.928,0.23047,0.39492
29.936,0.20508,0.38221
29.944,0.18945,0.3695
29.952,0.17969,0.35679
29.96,0.18555,0.34506
29.968,0.19531,0.33236
29.976,0.20508,0.32258
29.984,0.21484,0.31378
29.992,0.23047,0.30401</script>
  <!--acquisition-quality-->
<template id="qualityTemplate">
  <section id="qualityPanel" aria-labelledby="qTitle" hidden>
    <header class="q-head"><h3 id="qTitle">Acquisition quality</h3><span id="qStatus"></span></header>
    <div class="q-counts" aria-label="Acquisition checks">
      <span><i class="q-gap"></i>Gaps <b id="qGaps">—</b></span>
      <span>Missing samples <b id="qMissing">—</b></span>
      <span><i class="q-hold"></i>Holds <b id="qHolds">—</b></span>
      <span><i class="q-rail"></i>ADC limit hits <b id="qRails">—</b></span>
    </div>
    <canvas id="qStrip" tabindex="0" aria-label="Acquisition timeline. Select a time, or use the arrow keys to inspect flagged intervals."></canvas>
    <div class="q-scale"><span>Start · 0 s</span><span id="qSpan">—</span></div>
    <div class="q-foot"><p id="qDetails" aria-live="polite"></p>
      <div class="q-controls"><button id="qPrev" aria-label="Previous flagged interval">‹</button><button id="qNext" aria-label="Next flagged interval">›</button></div>
    </div>
  </section>
</template>
<style>
#qualityPanel{padding:14px 19px 13px;background:linear-gradient(115deg,#101e2a,#101c2e);border-top:1px solid #2b4051;text-align:left}
#qualityPanel .q-head,#qualityPanel .q-counts,#qualityPanel .q-foot,#qualityPanel .q-scale{display:flex;align-items:center;justify-content:space-between;gap:8px}
#qualityPanel h3{font:650 17px/1.2 var(--display,system-ui);margin:0;color:#eff5fc;letter-spacing:-.025em;text-transform:none}
#qStatus{color:#9bd4c8;font:12px/1.3 var(--mono,monospace);text-align:right}
#qualityPanel[data-flagged="true"] #qStatus{color:#f3ca84}
#qualityPanel .q-counts{justify-content:flex-start;gap:clamp(10px,2.5vw,27px);flex-wrap:wrap;margin:12px 0 9px;font-size:12px;color:#c7d6e0}
#qualityPanel .q-counts span{display:inline-flex;align-items:center;gap:5px}
#qualityPanel .q-counts b{color:#f4f9ff;font:600 13px var(--mono,monospace)}
#qualityPanel .q-counts i{display:inline-block;width:10px;height:7px}
#qualityPanel .q-gap{border:1px dashed #efbb69}
#qualityPanel .q-hold{background:repeating-linear-gradient(135deg,#c0a4ff 0 2px,#473650 2px 4px)}
#qualityPanel .q-rail{border-block:2px solid #ff829d}
#qStrip{display:block;width:100%;height:28px;cursor:crosshair;touch-action:pan-y;border-radius:3px}
#qualityPanel .q-scale{font:11px/1.3 var(--mono,monospace);color:#93a7b9;margin:3px 0 6px}
#qualityPanel .q-foot{align-items:center}
#qDetails{margin:0;color:#b1c6d2;font-size:12px;line-height:1.4}
#qualityPanel .q-controls{display:flex;gap:4px;flex:none}
#qualityPanel .q-controls button{min-width:32px;min-height:28px;padding:0 7px;font:20px/1 sans-serif}
@media(max-width:490px){#qualityPanel{padding:11px 10px}#qualityPanel h3{font-size:15px}#qStatus{font-size:10px}#qualityPanel .q-counts{gap:12px;margin:8px 0}#qDetails{font-size:11px}}
</style>
<script>
// Acquisition checks for a single GPIO4 trace. Times come from the device.
const AcquisitionQuality = (() => {
  const holdMicroseconds = 250000;
  const atRail = value => value === 0 || value === 4095;

  function scan(rows, period, expectedFirst = rows[0]?.[0]) {
    const events = [];
    let gaps = 0, holds = 0, rails = 0;
    const missingSamples = rows.length ? rows.at(-1)[0] - expectedFirst + 1 - rows.length : 0;
    if (rows.length && rows[0][0] > expectedFirst) {
      const [sequence, time] = rows[0];
      events.push({type:'gap', start:time, end:time, index:0, missing:sequence-expectedFirst, leading:true});
      gaps++;
    }
    let runStart = 0;
    for (let i = 0; i <= rows.length; i++) {
      const row = rows[i];
      const prior = rows[i - 1];
      if (!prior) continue;
      const missing = row ? row[0] - prior[0] - 1 : 0;
      const dt = row ? row[1] - prior[1] : 0;
      const gap = row && (missing > 0 || (period > 0 && dt > 1.75 * period));
      const changed = row && row[2] !== prior[2];
      const railRun = atRail(prior[2]);
      if (row && !gap && (!changed || (railRun && atRail(row[2])))) continue;

      const first = rows[runStart];
      const spanUs = Math.round((prior[1] - first[1]) * 1e6);
      if (railRun) {
        const hits = i - runStart;
        rails += hits;
        events.push({type:'rail', start:first[1], end:prior[1], index:runStart, hits});
      } else if (spanUs >= holdMicroseconds) {
        holds++;
        events.push({type:'hold', start:first[1], end:prior[1], index:runStart, value:first[2]});
      }
      if (gap) {
        gaps++;
        // A missing interval has no reading. Select the first real sample after it.
        events.push({type:'gap', start:prior[1], end:row[1], index:i, missing});
      }
      runStart = i;
    }
    return {events, gaps, holds, rails, missingSamples};
  }
  return {scan};
})();
if (typeof module !== 'undefined' && module.exports) module.exports = AcquisitionQuality;

document.addEventListener('DOMContentLoaded', () => {
  document.querySelector('.overview').before($('qualityTemplate').content.cloneNode(true));
  const panel = $('qualityPanel'), canvas = $('qStrip');
  const colours = {gap:'#f4be6e', hold:'#b59be3', rail:'#ff8fa6'};
  let cachedRows = null, cachedLength = -1, cachedPeriod = -1, lastLive = false;
  let quality = null, selected = -1, point = -1;
  const fmt = number => number.toLocaleString('en');
  const offset = time => (time - trace.rows[0][1]).toFixed(3) + ' s';

  function drawStrip() {
    if (panel.hidden || !quality) return;
    const width = Math.round(canvas.clientWidth), height = 28;
    if (width < 1) return;
    const ratio = window.devicePixelRatio || 1;
    canvas.width = Math.round(width * ratio); canvas.height = Math.round(height * ratio);
    const g = canvas.getContext('2d');
    g.scale(ratio, ratio); g.fillStyle = '#0a1725'; g.fillRect(0,0,width,height);
    if (!trace.rows.length) return;
    const first = trace.rows[0][1], span = trace.rows.at(-1)[1] - first;
    const x = time => span > 0 ? (width-1) * (time-first) / span : 0;
    g.fillStyle = '#315457'; g.fillRect(0,11,width,6);
    g.fillStyle = '#93b9b4';
    for (let i=0;i<=16;i++) g.fillRect(Math.min(width-1,Math.round(i*width/16)),i%4?12:8,1,i%4?4:12);
    for (const event of quality.events) {
      const left = Math.max(0,Math.min(width-3,Math.round(x(event.start))));
      const right = Math.max(left+3,Math.min(width,Math.ceil(x(event.end))));
      g.fillStyle = colours[event.type];
      if (event.type === 'gap') {
        g.fillStyle = '#30291e'; g.fillRect(left,5,right-left,18); g.fillStyle = colours.gap;
        for (let k=left;k<right;k+=5) g.fillRect(k,12,Math.min(3,right-k),4);
      } else if (event.type === 'hold') {
        g.fillRect(left,6,right-left,16); g.fillStyle = '#514263';
        for (let k=left+2;k<right;k+=5) g.fillRect(k,6,1,16);
      } else {
        g.fillRect(left,5,right-left,5); g.fillRect(left,18,right-left,5);
      }
    }
    if (point>=0 && trace.rows[point]) {
      const mark = Math.round(x(trace.rows[point][1]));
      g.fillStyle='#f6f8fb';g.fillRect(Math.min(width-2,mark),0,2,height);
    }
  }
  function showDetails() {
    const event = quality.events[selected];
    if (event) {
      let label;
      if (event.type==='gap') label = event.missing ? fmt(event.missing)+' missing '+(event.missing===1?'sample':'samples') : 'Device timing gap';
      if (event.type==='hold') label = 'Held at '+fmt(event.value)+' ADC counts';
      if (event.type==='rail') label = fmt(event.hits)+' ADC limit '+(event.hits===1?'hit':'hits');
      $('qDetails').textContent = event.leading ? label+' before the first saved reading' :
        label+' · '+offset(event.start)+' – '+offset(event.end)+' from start';
    } else if (point>=0 && trace.rows[point]) {
      $('qDetails').textContent = 'Selected '+offset(trace.rows[point][1])+' from start · '+fmt(trace.rows[point][2])+' ADC counts';
    } else {
      $('qDetails').textContent = live ? 'Stop capture to inspect the timeline.' :
        quality.events.length ? 'Select a marked interval to inspect its raw samples.' :
        'Holds mark a fixed value lasting at least 0.25 s. Limits are 0 and 4,095 counts.';
    }
  }
  function refresh() {
    panel.hidden = trace.kind !== 'bench';
    if (panel.hidden) {cachedRows=null; return;}
    const rows = trace.rows;
    const period = Math.round((stats ?? describe(rows,false)).period*1e6);
    if (cachedRows===rows && cachedLength===rows.length && cachedPeriod===period && lastLive===Boolean(live)) return;
    if (cachedRows!==rows || live) {selected=-1; point=-1;}
    cachedRows=rows;cachedLength=rows.length;cachedPeriod=period;lastLive=Boolean(live);
    quality=AcquisitionQuality.scan(rows,period/1e6,trace.expectedFirst);
    const count=quality.events.length, ready=rows.length>=2 && period>0;
    const locked=!ready || !count || Boolean(live);
    $('qNext').disabled=locked;$('qPrev').disabled=locked;
    $('qStatus').textContent=!ready?'Waiting for samples':count ? fmt(count)+' flagged '+(count===1?'interval':'intervals') : 'No acquisition flags';
    panel.dataset.flagged=String(count>0);
    for (const [id,value] of [['qGaps',quality.gaps],['qHolds',quality.holds],['qRails',quality.rails]]) $(id).textContent=ready?fmt(value):'—';
    $('qMissing').textContent=rows.length?fmt(quality.missingSamples):'—';
    $('qSpan').textContent=rows.length?(rows.at(-1)[1]-rows[0][1]).toFixed(2)+' s':'—';
    showDetails();drawStrip();
  }
  function choose(eventIndex,sampleIndex) {
    if (live || !trace.rows.length) return;
    selected=eventIndex;point=eventIndex>=0?quality.events[eventIndex].index:sampleIndex;
    stopPlay();setCursor(point);showDetails();drawStrip();
  }
  function step(direction) {
    refresh();
    if (!quality?.events.length || live) return;
    const n=quality.events.length;
    const next=selected<0?(direction>0?0:n-1):(selected+direction+n)%n;
    choose(next);
  }
  $('qPrev').onclick=()=>step(-1);$('qNext').onclick=()=>step(1);
  canvas.addEventListener('keydown',e=>{
    if (e.key!=='ArrowLeft' && e.key!=='ArrowRight') return;
    e.preventDefault();step(e.key==='ArrowRight'?1:-1);
  });
  canvas.addEventListener('click',e=>{
    refresh();
    if (!trace.rows.length || live || !quality) return;
    const rect=canvas.getBoundingClientRect(), first=trace.rows[0][1], span=trace.rows.at(-1)[1]-first;
    const time=first+Math.max(0,Math.min(1,(e.clientX-rect.left)/rect.width))*span;
    const tolerance=2*span/rect.width;
    const hit=quality.events.findIndex(event=>time>=event.start-tolerance && time<=event.end+tolerance);
    choose(hit,nearest(trace.rows,time));
  });
  new ResizeObserver(drawStrip).observe(canvas);
  refresh();window.setInterval(refresh,500);
});
</script>
<!--/acquisition-quality-->
  
  <script>
// A test source and an independent detector. The detector only receives sample rows.
const Rhythm = (() => {
  const median = values => quantile([...values].sort((a,b) => a-b), .5);
  function quantile(sorted, fraction) {
    const at = (sorted.length - 1) * fraction;
    return sorted[Math.floor(at)] + (sorted[Math.ceil(at)] - sorted[Math.floor(at)]) * (at % 1);
  }

  function generate(bpm = 60, seconds = 30, sampleHz = 200) {
    const rows = [];
    const period = 60 / bpm;
    const waves = [[.18,.09,.030],[.365,-.16,.012],[.40,1.05,.012],[.435,-.22,.015],[.67,.23,.052]];
    for (let i = 0; i < Math.round(seconds * sampleHz); i++) {
      const time = i / sampleHz;
      const phase = (time / period) % 1;
      const signal = waves.reduce((sum,[center,height,width]) =>
        sum + height * Math.exp(-.5 * ((phase-center)/width) ** 2), 0);
      rows.push([i, time, Number(signal.toFixed(5))]);
    }
    return rows;
  }

  function segmentPeaks(rows, first, end, dt, times, pairs) {
    const n = end - first;
    if (n < 3 || rows[end-1][1] - rows[first][1] < 1) return;
    // Subtract the local baseline before comparing either polarity of the QRS complex.
    const half = Math.max(2, Math.round(.10 / dt));
    const sums = new Float64Array(n + 1);
    for (let i = 0; i < n; i++) sums[i+1] = sums[i] + rows[first+i][2];
    const centered = new Float64Array(n);
    for (let i = 0; i < n; i++) {
      const left=Math.max(0,i-half), right=Math.min(n,i+half+1);
      centered[i]=rows[first+i][2] - (sums[right]-sums[left])/(right-left);
    }
    const ordered = Float64Array.from(centered).sort();
    const middle = quantile(ordered,.5);
    const up = quantile(ordered,.985)-middle, down = middle-quantile(ordered,.015);
    const polarity = up >= down ? 1 : -1;
    const noise = median(Array.from(centered, v => Math.abs(v-middle)));
    const excursion = Math.max(up,down);
    if (excursion < 1e-7 || excursion < 3.5*noise) return;
    const threshold = Math.max(.50*excursion, 4*noise);
    const peaks = [];
    for (let i=1; i<n-1; i++) {
      const strength = polarity * (centered[i]-middle);
      if (strength < threshold || strength <= polarity*(centered[i-1]-middle) ||
          strength < polarity*(centered[i+1]-middle)) continue;
      const t=rows[first+i][1], prior=peaks.at(-1);
      if (prior && t-prior.t < .28) {
        if (strength>prior.strength) peaks[peaks.length-1]={t,strength};
      } else peaks.push({t,strength});
    }
    for (let i=0; i<peaks.length; i++) {
      times.push(peaks[i].t);
      if (i>0) {
        const start = peaks[i-1].t, endTime = peaks[i].t;
        const seconds = endTime-start;
        pairs.push({start, end:endTime, seconds, inRange:seconds>=.30 && seconds<=2.0});
      }
    }
  }

  function measure(rows, dt, recent=false) {
    const peaks=[], pairs=[];
    const result={peaks, pairs, intervals:[], bpm:null, intervalMs:null, accepted:0, reason:'few'};
    if (!(dt>0) || rows.length<3) return result;
    let first=0;
    const continuous = i => rows[i][0]===rows[i-1][0]+1 && rows[i][1]-rows[i-1][1]<=1.75*dt;
    if (recent) {
      first=rows.length-1;
      while (first>0 && continuous(first)) first--;
    }
    for (let i=first+1; i<=rows.length; i++) {
      if (i<rows.length && continuous(i)) continue;
      segmentPeaks(rows,first,i,dt,peaks,pairs);
      first=i;
    }
    result.intervals=pairs.map(pair=>pair.seconds);
    const usable=pairs.filter(pair=>pair.inRange).map(pair=>pair.seconds);
    if (usable.length<3) return result;
    if (usable.length<pairs.length*.8) {result.reason='range';return result;}
    const interval=median(usable);
    if (median(usable.map(value=>Math.abs(value-interval))) > interval*.16) {result.reason='spread';return result;}
    if (recent && rows.at(-1)[1]-peaks.at(-1)>Math.max(1.2,1.8*interval)) {result.reason='old';return result;}
    result.intervalMs = interval*1000;
    result.bpm = 60/interval;
    result.accepted = usable.length;
    result.reason = 'ready';
    return result;
  }
  return {generate,measure};
})();
if (typeof module !== 'undefined' && module.exports) module.exports = Rhythm;

// Interval endpoints are detector timestamps in the original acquisition clock.
const BeatInspector = (() => {
  const reasons = {
    few:'Waiting for three usable peak intervals.',
    range:'Too many intervals fall outside the detector range.',
    spread:'Peak spacing varies too much for this estimator.',
    old:'No recent peak supports a current rate.',
    stale:'The live stream stopped advancing.',
    input:'Input amplitude or ADC limits prevent a rate estimate.'
  };
  let result=null, index=-1, lockedEnd=null, lastWidth=0, lastHeight=0, activePair=null;
  const reason = key => reasons[key] || reasons.few;
  function endIndex(pairs,time) {
    let low=0, high=pairs.length;
    while (low<high) {
      const mid=(low+high)>>>1;
      if (pairs[mid].end<time) low=mid+1; else high=mid;
    }
    return low;
  }
  function nearestPair(pairs,time) {
    const after=endIndex(pairs,time);
    if (after===0) return 0;
    if (after===pairs.length) return after-1;
    return time-pairs[after-1].end <= pairs[after].end-time ? after-1 : after;
  }
  function plot(canvas,pairs,selected,w,h) {
    const scale=Math.min(window.devicePixelRatio||1,3);
    canvas.width=Math.max(1,Math.round(w*scale));canvas.height=Math.max(1,Math.round(h*scale));
    const g=canvas.getContext('2d');g.scale(scale,scale);
    const left=8,right=w-8,start=pairs[0].start,span=pairs.at(-1).end-start;
    let low=Infinity,high=-Infinity;
    for (const p of pairs) {low=Math.min(low,p.seconds);high=Math.max(high,p.seconds);}
    const pad=Math.max(.025,(high-low)*.12),amplitude=high-low+2*pad;
    const x=t=>left+(t-start)/span*(right-left);
    const y=v=>h-7-(v-low+pad)/amplitude*(h-14);
    g.strokeStyle='#33405d';g.lineWidth=1;g.setLineDash([2,4]);
    g.beginPath();g.moveTo(left,h/2);g.lineTo(right,h/2);g.stroke();g.setLineDash([]);
    g.strokeStyle='#a798d5';g.lineWidth=1.3;g.beginPath();
    for (let i=0;i<pairs.length;i++) {
      const p=pairs[i];
      if (i && pairs[i-1].end===p.start) g.lineTo(x(p.end),y(p.seconds)); else g.moveTo(x(p.end),y(p.seconds));
    }
    g.stroke();
    for (const p of pairs) {
      g.fillStyle=p.inRange?'#cebfff':'#ffca85';
      g.fillRect(x(p.end)-1.5,y(p.seconds)-1.5,3,3);
    }
    const cx=x(selected.end),cy=y(selected.seconds);
    g.fillStyle='#bca5ff32';g.fillRect(Math.max(left,x(selected.start)),0,Math.max(2,cx-x(selected.start)),h);
    g.strokeStyle='#eee8ff';g.lineWidth=1;g.beginPath();g.moveTo(cx,0);g.lineTo(cx,h);g.stroke();
    g.fillStyle='#eee6ff';g.beginPath();g.arc(cx,cy,3.6,0,2*Math.PI);g.fill();
  }
  function render(enabled,next,blocked) {
    const panel=$('beatPanel'),canvas=$('beatTimeline');
    panel.hidden=!enabled;
    if (!enabled) {result=null;activePair=null;index=-1;lockedEnd=null;return;}
    const pairs=next?.pairs||[], previous=result;
    result=next;
    const selectedTime=lockedEnd??current()?.[1]??0;
    const selected=pairs.length?nearestPair(pairs,selectedTime):-1;
    activePair=pairs[selected]||null;
    const ready=Boolean(next?.bpm) && !blocked;
    $('beatBasis').textContent=ready?next.accepted.toLocaleString('en')+' intervals in the median rate estimate.':reason(blocked||next?.reason);
    $('beatMs').textContent=activePair?Math.round(activePair.seconds*1000).toLocaleString('en'):'—';
    $('beatPair').textContent=activePair?'Interval '+(selected+1)+' of '+pairs.length+' · '+(ready&&activePair.inRange?'Used in rate':activePair.inRange?'Rate withheld':'Outside range'):'No interval selected';
    $('beatTimes').textContent=activePair?activePair.start.toFixed(3)+' → '+activePair.end.toFixed(3)+' s':'';
    $('beatPrev').disabled=Boolean(live)||selected<=0;
    $('beatNext').disabled=Boolean(live)||selected<0||selected>=pairs.length-1;
    canvas.hidden=!activePair;
    canvas.setAttribute('aria-disabled',String(Boolean(live)||!activePair));
    canvas.setAttribute('aria-valuemax',String(Math.max(1,pairs.length)));
    canvas.setAttribute('aria-valuenow',String(Math.max(1,selected+1)));
    canvas.setAttribute('aria-valuetext',activePair?$('beatPair').textContent+', '+$('beatMs').textContent+' milliseconds':'No intervals');
    const w=canvas.clientWidth,h=canvas.clientHeight;
    if(activePair && w>16 && h>14 && (selected!==index || previous!==next || w!==lastWidth || h!==lastHeight))
      plot(canvas,pairs,activePair,w,h);
    lastWidth=w;lastHeight=h;index=selected;
  }
  function choose(i,time) {
    if (live || !result?.pairs[i]) return;
    const pair=result.pairs[i];stopPlay();setCursor(nearest(trace.rows,time??pair.end));lockedEnd=pair.end;
  }
  function pickPeak(time,tolerance) {
    const pairs=result?.pairs;
    if (!pairs?.length || live) return false;
    const after=endIndex(pairs,time);
    const nearby=pairs.slice(Math.max(0,after-1),Math.min(pairs.length,after+2));
    const marks=nearby.flatMap(p=>[p.start,p.end]);
    const peak=marks.reduce((a,b)=>Math.abs(b-time)<Math.abs(a-time)?b:a);
    if (Math.abs(peak-time)>tolerance) return false;
    let i=endIndex(pairs,peak);
    if (i>=pairs.length || (pairs[i].end!==peak && pairs[i].start!==peak)) return false;
    choose(i,peak);return true;
  }
  function bind() {
    $('beatPrev').onclick=()=>choose(index-1);$('beatNext').onclick=()=>choose(index+1);
    const canvas=$('beatTimeline');
    canvas.onkeydown=e=>{
      if (live || !result?.pairs.length || !['ArrowLeft','ArrowRight','Home','End'].includes(e.key)) return;
      e.preventDefault();
      const i=e.key==='Home'?0:e.key==='End'?result.pairs.length-1:index+(e.key==='ArrowRight'?1:-1);
      choose(i);
    };
    canvas.onclick=e=>{
      if (live || !result?.pairs.length) return;
      const box=canvas.getBoundingClientRect(),pairs=result.pairs;
      const fraction=Math.max(0,Math.min(1,(e.clientX-box.left-8)/Math.max(1,box.width-16)));
      choose(nearestPair(pairs,pairs[0].start+fraction*(pairs.at(-1).end-pairs[0].start)));
    };
  }
  return {bind,render,pickPeak,reason,clear:()=>{lockedEnd=null;},selected:()=>activePair};
})();

'use strict';
const $ = id => document.getElementById(id);
const referenceRows = $('reference').textContent.trim().split('\n').map((line,i)=>[i,...line.split(',').map(Number)]);
const demo = {title:'BIDMC · Record 02',kind:'recorded',origin:'PhysioNet BIDMC v1.0.0 · Record 02 · 125 Hz. Public paired recording.',rows:referenceRows};
const testTrace = {title:'60 BPM reference',kind:'synthetic',origin:'Software-generated ECG-shaped test signal · 60 BPM setpoint, 200 Hz. No hardware input.',rows:Rhythm.generate()};
const LIMIT=180000;
let trace=demo,cursor=89,windowSeconds=4,viewStart=0,playing=false,lastFrame=0,playOrigin=0,playStart=0;
let markA=null,markB=null;
let stats=null,dirty=true,live=null,serialPort=null,serialReader=null,serialWriter=null,pendingConnection=false;
let generation=0,controller=null,boot='',latestSeq=-1,lastArrival=0,qualityDirty=true,lastQuality=0,lastPaint=0,wireBuffer='';
let wifiPhase='';
let packagedBench=null,openedFromFile=false;
let rhythmResult=null;
let navigatorCache=null;
const isPaired=()=>trace.kind==='recorded';
const current=()=>trace.rows[cursor];
const msg=s=>{$('notice').textContent=s;};
function atOrAfter(rows,t){
 let a=0,b=rows.length;
 while(a<b){const m=(a+b)>>>1;if(rows[m][1]<t)a=m+1;else b=m;}
 return a;
}
function nearest(rows,t){
 const i=atOrAfter(rows,t);
 if(!i)return 0;if(i>=rows.length)return rows.length-1;
 return t-rows[i-1][1]<=rows[i][1]-t?i-1:i;
}
function describe(rows,paired){
 let periods=[],gaps=0,rails=0,minAdc=Infinity,maxAdc=-Infinity;const stride=Math.max(1,Math.floor((rows.length-1)/4096));
 for(let i=1;i<rows.length;i+=stride){const dt=rows[i][1]-rows[i-1][1];if(dt>0)periods.push(dt);}
 periods.sort((a,b)=>a-b);
 const period=periods.length?periods[Math.floor(periods.length/2)]:0;
 for(let i=0;i<rows.length;i++){
  if(i&&(rows[i][0]!==rows[i-1][0]+1||(period>0&&rows[i][1]-rows[i-1][1]>1.75*period)))gaps++;
  if(!paired){
   const value=rows[i][2];
   if(value===0||value===4095)rails++;
   minAdc=Math.min(minAdc,value);maxAdc=Math.max(maxAdc,value);
  }
 }
 return {period,gaps,rails,minAdc,maxAdc};
}
function range(){
 const rows=trace.rows;if(!rows.length)return [0,windowSeconds];
 const first=rows[0][1],last=rows[rows.length-1][1];
 viewStart=Math.min(Math.max(first,last-windowSeconds),Math.max(first,viewStart));
 return [viewStart,viewStart+windowSeconds];
}
function follow(){
 if(!current())return;
 const t=current()[1],[a,b]=range();
 if(t<a||t>b)viewStart=t-windowSeconds*.5;
 range();
}
function setCursor(i){BeatInspector.clear();cursor=Math.max(0,Math.min(trace.rows.length-1,i));follow();dirty=true;}
function stopPlay(){playing=false;dirty=true;}
function loadTrace(next,note,fromFile=false){
 stopPlay();BeatInspector.clear();markA=null;markB=null;trace=next;openedFromFile=fromFile;cursor=0;viewStart=next.rows[0]?.[1]??0;stats=null;qualityDirty=true;dirty=true;msg(note||'');
}
function startReplay(){
 const rows=trace.rows;if(!rows.length)return;
 if(cursor>=rows.length-1)setCursor(0);
 playOrigin=rows[cursor][1];playStart=performance.now();playing=true;dirty=true;
}
function getViewportRows(rows,a,b){return [Math.max(0,atOrAfter(rows,a)-1),Math.min(rows.length,atOrAfter(rows,b)+1)];}
function draw(canvas,col,unit,color){
 const rect=canvas.getBoundingClientRect();if(rect.width<2||rect.height<2)return;
 const w=rect.width,h=rect.height,ratio=Math.min(window.devicePixelRatio||1,3);
 if(canvas.width!==Math.round(w*ratio)||canvas.height!==Math.round(h*ratio)){canvas.width=Math.round(w*ratio);canvas.height=Math.round(h*ratio);}
 const ctx=canvas.getContext('2d');ctx.setTransform(ratio,0,0,ratio,0,0);ctx.clearRect(0,0,w,h);
 const L=w<400?40:49,R=12,T=11,B=26,pw=w-L-R,ph=h-T-B,[a,b]=range(),rows=trace.rows;
 const [start,stop]=getViewportRows(rows,a,b);let lo=Infinity,hi=-Infinity;
 for(let j=start;j<stop;j++){lo=Math.min(lo,rows[j][col]);hi=Math.max(hi,rows[j][col]);}
 if(!Number.isFinite(lo)){lo=0;hi=1;}
 let pad=(hi-lo)*.14;if(!pad)pad=unit==='counts'?20:.05;
 lo-=pad;hi+=pad;if(unit==='counts'){lo=Math.max(0,lo);hi=Math.min(4095,hi);if(hi<=lo)hi=lo+1;}
 if(unit==='counts'&&$('adcScale').value==='full'){lo=0;hi=4095;}
 const x=t=>L+(t-a)/(b-a)*pw,y=v=>T+(hi-v)/(hi-lo)*ph;
 ctx.font='11px "IBM Plex Mono",Consolas,monospace';ctx.lineWidth=1;
 const columns=pw>580?40:20;
 for(let k=0;k<=columns;k++){
  const u=Math.round(L+k*pw/columns)+.5;
  ctx.strokeStyle=k%(columns/4)===0?'#29434d':'#182b34';
  ctx.beginPath();ctx.moveTo(u,T);ctx.lineTo(u,h-B);ctx.stroke();
 }
 for(let k=0;k<=8;k++){
  const yy=Math.round(T+k*ph/8)+.5;
  ctx.strokeStyle=k%2===0?'#29414a':'#182b34';ctx.beginPath();ctx.moveTo(L,yy);ctx.lineTo(w-R,yy);ctx.stroke();
  if(k%4===0){ctx.fillStyle='#a5bbc5';ctx.textAlign='right';const val=hi-(hi-lo)*k/8;ctx.fillText(unit==='counts'?Math.round(val):val.toFixed(2),L-6,yy+4);}
 }
 ctx.fillStyle='#a5bbc5';for(let k=0;k<=4;k++){ctx.textAlign=k===4?'right':k===0?'left':'center';ctx.fillText((a+(b-a)*k/4).toFixed(b-a<=2?2:1)+'s',L+k*pw/4,h-6);}
 ctx.save();ctx.beginPath();ctx.rect(L,T,pw,ph);ctx.clip();
 if(markA!==null&&markB!==null){
  ctx.fillStyle='#f6c88320';const x0=x(Math.min(markA,markB)),x1=x(Math.max(markA,markB));ctx.fillRect(x0,T,x1-x0,ph);
 }
 for(const [t,name] of [[markA,'A'],[markB,'B']]){
  if(t===null||t<a||t>b)continue;const pos=x(t);ctx.strokeStyle='#dfbd89';ctx.beginPath();ctx.moveTo(pos,T);ctx.lineTo(pos,T+ph);ctx.stroke();
  ctx.fillStyle='#dfbd89';ctx.textAlign=pos>w-R-12?'right':'left';ctx.fillText(name,pos+1,T+10);
 }
 if(col===2 && BeatInspector.selected()){
  const pair=BeatInspector.selected(),x0=Math.max(L,x(pair.start)),x1=Math.min(w-R,x(pair.end));
  if(x1>x0){ctx.fillStyle='#b6a2ff19';ctx.fillRect(x0,T,x1-x0,ph);ctx.fillStyle='#b9a9fc';ctx.fillRect(x0,T+9,x1-x0,1);}
 }
 if(col===2 && rhythmResult?.peaks.length && (!live || performance.now()-lastArrival<=1500)){
  ctx.fillStyle='#c9c0ff';
  for(const t of rhythmResult.peaks){
   if(t<a||t>b)continue;
   const p=x(t);ctx.beginPath();ctx.moveTo(p-3.5,T+2);ctx.lineTo(p+3.5,T+2);ctx.lineTo(p,T+7);ctx.closePath();ctx.fill();
  }
 }
 ctx.lineWidth=2;ctx.lineJoin='round';ctx.strokeStyle=color;ctx.beginPath();
 for(let j=start;j<stop;j++){
  const row=rows[j],prior=rows[j-1],gap=j===start||row[0]!==prior[0]+1||(stats?.period&&row[1]-prior[1]>stats.period*1.75);
  if(gap){
   if(j>start){const gx=x(prior[1]),dx=x(row[1])-gx;ctx.fillStyle='#e6916926';ctx.fillRect(gx,T,Math.max(2,dx),ph);}
   ctx.moveTo(x(row[1]),y(row[col]));
  }else ctx.lineTo(x(row[1]),y(row[col]));
 }
 ctx.shadowColor=color;ctx.shadowBlur=unit==='counts'?1:4;ctx.stroke();ctx.shadowBlur=0;
 const row=current();if(row&&row[1]>=a&&row[1]<=b){
  const cx=x(row[1]),cy=y(row[col]);ctx.strokeStyle='#ced9c8';ctx.lineWidth=1;ctx.setLineDash([3,4]);ctx.beginPath();ctx.moveTo(cx,T);ctx.lineTo(cx,h-B);ctx.stroke();ctx.setLineDash([]);ctx.fillStyle=color;ctx.beginPath();ctx.arc(cx,cy,3.5,0,Math.PI*2);ctx.fill();
 }ctx.restore();
}
function paintNavigator(rows) {
 const canvas=$('atlas'),w=Math.floor(canvas.getBoundingClientRect().width),h=31;
 if(w<2)return;
 const ctx=canvas.getContext('2d'),dpr=Math.min(window.devicePixelRatio||1,3);
 if(canvas.width!==Math.round(w*dpr)||canvas.height!==Math.round(h*dpr)){
  canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);
 }
 ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);
 const begin=rows[0]?.[1],end=rows.at(-1)?.[1],span=end-begin;
 $('atlasSpan').textContent=span>0?span.toFixed(1)+' s':'—';
 canvas.setAttribute('aria-disabled',String(Boolean(live)||!(span>0)));
 canvas.setAttribute('aria-valuemax',String(Math.max(0,rows.length-1)));
 canvas.setAttribute('aria-valuenow',String(cursor));
 canvas.setAttribute('aria-valuetext',current()?current()[1].toFixed(3)+' seconds':'Waiting for samples');
 if(!(span>0))return;
 const x=t=>(t-begin)/span*(w-1);
 if(!navigatorCache || navigatorCache.rows!==rows || navigatorCache.width!==w ||
    (navigatorCache.length!==rows.length && (!live||performance.now()-navigatorCache.made>500))){
  const bins=Array.from({length:w},()=>[Infinity,-Infinity]);
  let low=Infinity,high=-Infinity;
  for(const row of rows){
   const bin=bins[Math.min(w-1,Math.max(0,Math.floor(x(row[1]))))],value=row[2];
   bin[0]=Math.min(bin[0],value);bin[1]=Math.max(bin[1],value);low=Math.min(low,value);high=Math.max(high,value);
  }
  const y=v=>h-4-(v-low)/Math.max(high-low,.00001)*(h-8);
  const path=new Path2D();
  bins.forEach(([lo,hi],i)=>{if(lo<=hi){path.moveTo(i+.5,y(lo)+.55);path.lineTo(i+.5,y(hi)-.55);}});
  navigatorCache={path,rows,width:w,length:rows.length,made:performance.now()};
 }
 const [a,b]=range(),xa=Math.max(0,x(a)),xb=Math.min(w,x(b));
 ctx.fillStyle='#7bcff41e';ctx.fillRect(xa,1,Math.max(1,xb-xa),h-2);
 ctx.strokeStyle='#7bc8d6';ctx.lineWidth=1;ctx.stroke(navigatorCache.path);
 ctx.strokeStyle='#91caf0';ctx.strokeRect(xa+.5,1.5,Math.max(1,xb-xa-1),h-3);
 ctx.fillStyle='#e7f2ff';ctx.fillRect(Math.min(w-2,Math.max(0,x(current()[1]))),0,2,h);
}
function paintDial(value, maximum, isRate) {
 const canvas=$('dialFace'), rect=canvas.getBoundingClientRect(), w=rect.width,h=rect.height;
 if(w<2||h<2)return;
 const dpr=Math.min(window.devicePixelRatio||1,3), ctx=canvas.getContext('2d');
 if(canvas.width!==Math.round(w*dpr)||canvas.height!==Math.round(h*dpr)){
  canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);
 }
 ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);
 const cx=w/2,cy=h*.52,r=Math.min(w*.46,h*.46),start=Math.PI*.77,arc=Math.PI*1.46;
 const frac=Number.isFinite(value)?Math.max(0,Math.min(1,value/maximum)):null;
 const color=isRate?'#baaeff':'#77f1ce';
 const angle=f=>start+f*arc;
 function ring(rad,a,b,ink,width){
  ctx.beginPath();ctx.arc(cx,cy,rad,a,b);ctx.strokeStyle=ink;ctx.lineWidth=width;ctx.stroke();
 }
 ring(r*.93,start,angle(1),'#39506a',Math.max(2,r*.05));
 ring(r*.73,start,angle(1),'#3a536d',1);
 if(frac!==null){
  const gradient=ctx.createLinearGradient(cx-r,0,cx+r,0);
  gradient.addColorStop(0,'#72deec');gradient.addColorStop(1,color);
  ring(r*.93,start,angle(frac),gradient,Math.max(2,r*.055));
 }
 for(let k=0;k<=48;k++){
  const a=angle(k/48),major=k%6===0;
  const inner=r*(major?.76:.82),outer=r*.865;
  ctx.beginPath();ctx.moveTo(cx+Math.cos(a)*inner,cy+Math.sin(a)*inner);
  ctx.lineTo(cx+Math.cos(a)*outer,cy+Math.sin(a)*outer);
  ctx.strokeStyle=major?'#a6bad3':'#627795';ctx.lineWidth=major?1.4:1;ctx.stroke();
 }
 if(frac!==null){
  const a=angle(frac),dx=cx+Math.cos(a)*r*.93,dy=cy+Math.sin(a)*r*.93;
  ctx.fillStyle=color;ctx.shadowColor=color;ctx.shadowBlur=6;ctx.beginPath();ctx.arc(dx,dy,r>63?3:2,0,2*Math.PI);ctx.fill();ctx.shadowBlur=0;
 }
 if(h>90){
  ctx.fillStyle='#bed1e4';ctx.font='10px Consolas,monospace';ctx.textAlign='center';
  ctx.fillText('0',cx-.58*r,cy+.73*r);
  ctx.fillText(maximum.toLocaleString('en'),cx+.58*r,cy+.73*r);
 }
}
function render(now){
 if(typeof PadsRecorder!=='undefined'&&PadsRecorder.visible()){PadsRecorder.paint();return;}
 const rows=trace.rows,row=current(),paired=isPaired(),connected=Boolean(live);
 const synthetic=trace.kind==='synthetic',bench=trace.kind==='bench',simulator=bench&&trace.title==='ECG simulator';
 if(!stats||(qualityDirty&&(!connected||now-lastQuality>700))){
  stats=describe(rows,!bench);
  if(rows.length&&trace.expectedFirst<rows[0][0])stats.gaps++;
  rhythmResult=null;
  if(!bench||simulator){
   const inspected=connected&&rows.length?rows.slice(atOrAfter(rows,rows.at(-1)[1]-30)):rows;
   const input=simulator&&connected?describe(inspected,false):stats;
   if(!simulator || (input.rails<=.005*inspected.length && input.maxAdc-input.minAdc>=24))
    rhythmResult=Rhythm.measure(inspected,stats.period,connected);
  }
  qualityDirty=false;lastQuality=now;
 }
 const isReference=paired&&trace.origin===demo.origin;
 const recovering=connected&&Boolean(wifiPhase);
 const stale=connected&&(recovering||(rows.length>0&&now-lastArrival>1500));
 const receiving=connected&&rows.length>0&&!stale;
 let sourceLabel=openedFromFile?'Saved bench input · ADC counts':'Bench capture · ADC counts';
 if(bench&&!connected&&!openedFromFile&&!rows.length&&boardPage())sourceLabel='Board ready · ADC counts';
 if(paired) sourceLabel=isReference?'Recorded replay · PhysioNet BIDMC 02':'Recorded replay · paired signals';
 if(synthetic) sourceLabel='Software test · generated waveform';
 if(connected) sourceLabel=receiving?'Live bench input · ADC counts':recovering?'Recovering bench input · ADC counts':stale?'Bench stream stale · ADC counts':'Waiting for bench samples';
 $('source').textContent=sourceLabel;
 $('source').dataset.mode=receiving?'live':paired?'reference':synthetic?'test':'recording';
 for(const [id,selected] of [['modeBench',bench],['modeTest',synthetic],['modeHuman',isReference]]){
  $(id).setAttribute('aria-pressed',String(selected));$(id).disabled=connected||pendingConnection;
 }
 $('linkStatus').dataset.status=receiving?'receiving':stale?'stale':(connected||pendingConnection)?'waiting':'offline';
 $('linkStatus').textContent=connected?live+' · '+(wifiPhase||(receiving?'receiving':stale?'stream stale':'waiting for samples')):
     pendingConnection?'Bench connection pending':'Live capture off';
 $('state').textContent=connected?(recovering?'Recovering':receiving?'Receiving':stale?'Stream stale':'Waiting'):(playing?'Playing':'Paused');
 $('explanation').textContent=synthetic?'A generated signal exercises the viewer’s detector. Its setpoint is independent of the measured peak times.':paired?'Electrical activity and optical pulse from the same recording.':
     trace.title==='ECG simulator'?'GPIO4 shows the simulator input in ADC counts. Compare the spacing of its peaks with the simulator setting.':
     'Each count is a digital reading of the voltage at GPIO4. Heart rate is unmeasured.';
 $('title').textContent=trace.title;
 $('details').textContent=trace.origin;
 $('credit').hidden=!isReference;
 $('ch1').textContent=paired?'ECG · Lead II':synthetic?'Generated ECG waveform':'SEN0213 · Analog output';
 $('track2').hidden=!paired;
 $('scope').dataset.channels=paired?'2':'1';
 $('referenceNumbers').hidden=bench;
 $('benchNumbers').hidden=!bench;
 $('scaleControl').hidden=!bench;
 const dataEnd=rows.at(-1)?.[1],seconds=row?.[1];$('span').textContent=rows.length?(dataEnd-rows[0][1]).toFixed(3)+' s loaded':'Waiting for samples';
 $('clock').textContent=row?seconds.toFixed(3)+' s':'—';$('sampleId').textContent=row?'#'+row[0]:'—';
 if(!bench){
  $('voltageLabel').textContent=paired?'ECG · Lead II':'Test amplitude';
  $('secondaryLabel').textContent=paired?'Optical pulse':'Samples';
  $('secondaryUnit').textContent=paired?'NU':'';
  $('inspect1').textContent=row?row[2].toFixed(5):'—';
  $('inspect2').textContent=paired?(row?row[3].toFixed(5):'—'):rows.length.toLocaleString('en');
  $('fileTime').textContent=row?seconds.toFixed(3):'—';
 }else{
  $('filmADC').textContent=row?String(row[2]):'—';
  $('filmCount').textContent=rows.length.toLocaleString('en');
  $('filmTime').textContent=row?seconds.toFixed(6):'—';
 }
 const rateMode=!bench||simulator;
 const blocked=stale?'stale':simulator&&!rhythmResult?'input':null;
 const measured=blocked?null:rhythmResult?.bpm??null;
 BeatInspector.render(rateMode,stale?null:rhythmResult,blocked);
 $('dialTitle').textContent=rateMode?'Detected rate':'GPIO4 input level';
 $('dialValue').textContent=rateMode?(measured===null?'—':measured.toFixed(1)):(row?row[2]:'—');
 $('dialUnit').textContent=rateMode?'BPM':'ADC counts';
 $('metricOneLabel').textContent=rateMode?'Peak interval':'Observed range';
 $('metricOne').textContent=rateMode?(measured===null?'—':Math.round(rhythmResult.intervalMs).toLocaleString('en')+' ms'):
    (row&&Number.isFinite(stats.minAdc)?stats.minAdc+'–'+stats.maxAdc:'—');
 $('metricTwoLabel').textContent=rateMode?'Intervals used':'Heart rate';
 $('metricTwo').textContent=rateMode?String(measured===null?0:rhythmResult.accepted):'Unmeasured';
 $('measureBasis').textContent=!rateMode?'Selected sample on the full 12-bit input scale.':
    measured===null?BeatInspector.reason(blocked||rhythmResult?.reason):
    ((connected?'Recent 30 s':trace===testTrace?'Setpoint 60 BPM':trace===demo?'PhysioNet · first 30 s':'Loaded trace')+' · median peak interval.');
 paintDial(rateMode?measured:row?.[2],rateMode?200:4095,rateMode);
 paintNavigator(rows);
 $('r1').textContent=bench?'12-bit ADC counts':rhythmResult?.peaks.length?'▾ Select a peak · mV':'Millivolts · mV';
 $('cadence').textContent=stats.period?(1/stats.period).toFixed(1)+' Hz':'—';
 $('count').hidden=bench;$('countLabel').hidden=bench;$('count').textContent=rows.length.toLocaleString('en');$('gaps').textContent=String(stats.gaps);
 $('rangeLabel').hidden=!bench;$('adcRange').hidden=!bench;
 $('adcRange').textContent=Number.isFinite(stats.minAdc)?stats.minAdc+'–'+stats.maxAdc+' counts':'—';
 $('adcMeter').hidden=!bench||!row;
 if(bench&&row){
  $('adcEnvelope').style.left=(100*stats.minAdc/4095)+'%';
  $('adcEnvelope').style.width=(100*(stats.maxAdc-stats.minAdc)/4095)+'%';
  $('adcTick').style.left=(100*row[2]/4095)+'%';
 }
 $('gaps').dataset.alert=String(stats.gaps>0);$('rails').dataset.alert=String(stats.rails>0);
 $('rails').textContent=bench?String(stats.rails):'—';$('railLabel').hidden=!bench;$('rails').hidden=!bench;
 $('seek').max=Math.max(0,rows.length-1);$('seek').value=cursor;$('seek').disabled=connected||rows.length<2;
 $('seek').setAttribute('aria-valuetext',row?seconds.toFixed(6)+' seconds, sample '+row[0]:'No samples');
 $('connect').textContent=connected?'Stop capture':'Connect bench';$('connect').disabled=pendingConnection;
 $('quickRecord').hidden=!boardPage()||connected;
 $('quickRecord').disabled=pendingConnection;
 $('previewSignal').hidden=connected||(!boardPage()&&(!bench||!rows.length));
 $('previewSignal').disabled=pendingConnection;
 $('previewSignal').textContent=boardPage()?'Live preview':'Inspect signal';
 $('connect').classList.toggle('primary',connected||!boardPage());
 $('connect').classList.toggle('stop',connected);
 $('play').textContent=playing?'Pause':'Play';$('play').disabled=connected||rows.length<2;$('reset').disabled=connected||!rows.length;
 $('save').disabled=connected||!rows.length;$('open').disabled=connected||pendingConnection;$('export').disabled=connected||!rows.length;
 $('markA').disabled=connected||!row;$('markB').disabled=connected||!row;$('clearMarks').hidden=markA===null&&markB===null;
 $('delta').textContent=markA!==null&&markB!==null?Math.abs((markA-markB)*1000).toFixed(1)+' ms':'—';
 $('markTimes').textContent=markA===null&&markB===null?'Place A and B at two samples to measure their time apart.':('A '+(markA===null?'—':markA.toFixed(3)+' s')+'   /   B '+(markB===null?'—':markB.toFixed(3)+' s'));
 draw($('wave1'),2,bench?'counts':'mV','#70f4cf');if(paired)draw($('wave2'),3,'NU','#8bbdff');
}
function tick(now){
 if(playing){
  const rows=trace.rows,t=playOrigin+(now-playStart)/1000;setCursor(nearest(rows,t));
  if(t>=rows.at(-1)[1]){if(trace===testTrace)startReplay();else stopPlay();}
 }
 if(live&&now-lastFrame>400)dirty=true;
 if(dirty&&now-lastPaint>25){render(now);dirty=false;lastFrame=now;lastPaint=now;}
 requestAnimationFrame(tick);
}
function checkRecord(obj){
 if(!obj||obj.format!=='pertzel-ecg-1'||!['recorded','bench','synthetic'].includes(obj.kind)||!Array.isArray(obj.rows)||obj.rows.length<1||obj.rows.length>LIMIT)throw Error('Unsupported clip or sample count.');
 const paired=obj.kind==='recorded';let seq=-1,time=-Infinity;
 for(const r of obj.rows){
  if(!Array.isArray(r)||r.length!==(paired?4:3)||!r.every(Number.isFinite)||!Number.isSafeInteger(r[0])||r[0]<=seq||r[1]<=time||r[1]<0||(obj.kind==='bench'&&(!Number.isInteger(r[2])||r[2]<0||r[2]>4095)))throw Error('Invalid sample values, order or timestamps.');
  [seq,time]=r;
 }
 const record={title:String(obj.title||'Imported trace').slice(0,100),kind:obj.kind,origin:String(obj.origin||'Imported from file.').slice(0,480),rows:obj.rows};
 if(obj.kind==='bench'&&obj.input==='electrode-input')record.input='electrode-input';
 if(obj.expectedFirst!==undefined){
  if(obj.kind!=='bench'||!Number.isSafeInteger(obj.expectedFirst)||obj.expectedFirst<0||obj.expectedFirst>obj.rows[0][0])throw Error('Invalid recording start sequence.');
  record.expectedFirst=obj.expectedFirst;
 }
 return record;
}
function parseFile(text,name){
 const clean=text.replace(/^\uFEFF/,'').trim();
 if(clean.startsWith('{'))return checkRecord(JSON.parse(clean));
 const lines=clean.split(/\r?\n/);let meta;
 if(lines[0].startsWith('# ')){meta=JSON.parse(lines.shift().slice(2));}
 const names=lines.shift().split(',').map(x=>x.trim().replace(/^"|"$/g,'').trim());
 const known=names.includes('Time [s]')&&names.includes('II')&&names.includes('PLETH');
 if(!known&&!meta)throw Error('Choose a BIDMC Signals CSV, a Studio CSV or a Studio JSON clip.');
 const cols=known?['Time [s]','II','PLETH']:meta.kind==='synthetic'?['seq','time_s','generated_mV']:(meta.kind==='bench'?['seq','time_s','adc_count']:['seq','time_s','ecg_ii_mV','ppg_NU']);
 const indexes=cols.map(n=>names.indexOf(n));if(indexes.includes(-1))throw Error('Missing time or signal columns.');
 if(lines.length>LIMIT)throw Error('File is larger than the 180,000-sample limit.');
 const rows=lines.map((line,i)=>{const data=line.split(',');const v=indexes.map(j=>data[j]?.trim()?Number(data[j]):NaN);return known?[i,...v]:v;});
 return checkRecord(known?{format:'pertzel-ecg-1',title:name,kind:'recorded',origin:'Imported paired CSV · II (mV) and PLETH (normalized). Source supplied by file owner.',rows}:{...meta,rows});
}
function download(name,data,mime){
 const a=document.createElement('a'),url=URL.createObjectURL(new Blob([data],{type:mime}));a.href=url;a.download=name;document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(url),5000);
}
$('markA').onclick=()=>{stopPlay();if(current())markA=current()[1];dirty=true;};
$('markB').onclick=()=>{stopPlay();if(current())markB=current()[1];dirty=true;};
$('clearMarks').onclick=()=>{markA=null;markB=null;dirty=true;};
function meta(rows=trace.rows,record=trace){
 const fields={format:'pertzel-ecg-1',title:record.title,kind:record.kind,origin:record.origin};
 if(record.input==='electrode-input')fields.input=record.input;
 if(record.expectedFirst!==undefined&&rows[0]===record.rows[0])fields.expectedFirst=record.expectedFirst;
 return fields;
}
function slug(record=trace){return record.title.replace(/[^a-zA-Z0-9]+/g,'-').replace(/-$/,'').toLowerCase()||'trace';}
$('save').onclick=()=>{const [a,b]=range();const rows=trace.rows.filter(r=>r[1]>=a&&r[1]<=b);if(!rows.length)return msg('The current window is empty.');download(slug()+'-clip.json',JSON.stringify({...meta(rows),rows}),'application/json');msg('Saved the visible window · '+rows.length+' samples. Reopen it with Open trace.');};
function exportRecording(record){
 const columns=record.kind==='recorded'?'seq,time_s,ecg_ii_mV,ppg_NU':record.kind==='synthetic'?'seq,time_s,generated_mV':'seq,time_s,adc_count';
 download(slug(record)+'.csv','# '+JSON.stringify(meta(record.rows,record))+'\n'+columns+'\n'+record.rows.map(r=>r.join(',')).join('\n')+'\n','text/csv');
}
$('export').onclick=()=>{exportRecording(trace);msg('Exported all '+trace.rows.length+' samples with source, units and device or file times.');};
$('play').onclick=()=>playing?stopPlay():startReplay();$('reset').onclick=()=>{stopPlay();setCursor(0);};
$('seek').oninput=e=>{stopPlay();setCursor(Number(e.target.value));};
$('windowSize').onchange=e=>{windowSeconds=Number(e.target.value);viewStart=(current()?.[1]||0)-windowSeconds*.5;range();dirty=true;};
$('adcScale').onchange=()=>{dirty=true;};
function seekOverview(e){
 if(live||trace.rows.length<2)return;
 const rect=$('atlas').getBoundingClientRect(),fraction=Math.max(0,Math.min(1,(e.clientX-rect.left)/rect.width));
 const first=trace.rows[0][1],last=trace.rows.at(-1)[1];
 stopPlay();setCursor(nearest(trace.rows,first+fraction*(last-first)));
}
$('atlas').onpointerdown=e=>{seekOverview(e);$('atlas').setPointerCapture(e.pointerId);};
$('atlas').onpointermove=e=>{if(e.buttons===1)seekOverview(e);};
$('atlas').onkeydown=e=>{
 if(live||!current()||!['ArrowLeft','ArrowRight','Home','End'].includes(e.key))return;
 e.preventDefault();stopPlay();
 if(e.key==='Home'||e.key==='End')setCursor(e.key==='Home'?0:trace.rows.length-1);
 else setCursor(nearest(trace.rows,current()[1]+(e.key==='ArrowRight'?.5:-.5)));
};
for(const id of ['wave1','wave2']){
 const c=$(id);
 function point(e){
  if(live||!trace.rows.length)return;
  const box=c.getBoundingClientRect(),left=box.width<400?40:49,width=box.width-left-12;
  const pct=Math.max(0,Math.min(1,(e.clientX-box.left-left)/width)),[a,b]=range(),time=a+pct*(b-a);
  if(id==='wave1'&&e.clientY-box.top<=25&&BeatInspector.pickPeak(time,8*(b-a)/width))return;
  stopPlay();setCursor(nearest(trace.rows,time));
 }
 c.onpointerdown=e=>{point(e);c.setPointerCapture(e.pointerId);};c.onpointermove=e=>{if(e.buttons===1)point(e);};
 c.onkeydown=e=>{if(!live&&['ArrowLeft','ArrowRight'].includes(e.key)){e.preventDefault();stopPlay();setCursor(cursor+(e.key==='ArrowLeft'?-1:1));}};
}
function openDialog(id){const dlg=$(id);if(typeof dlg.showModal==='function')dlg.showModal();else dlg.setAttribute('open','');}
function closeDialog(d){if(typeof d.close==='function')d.close();else d.removeAttribute('open');}
document.querySelectorAll('.close').forEach(b=>b.onclick=()=>closeDialog(b.closest('dialog')));
$('open').onclick=()=>openDialog('choices');$('chooseFile').onclick=()=>{closeDialog($('choices'));$('file').click();};
$('example').onclick=()=>{closeDialog($('choices'));loadTrace(demo,'Loaded recorded reference.');setCursor(89);};
$('modeHuman').onclick=()=>{loadTrace(demo,'');setCursor(89);};
$('modeTest').onclick=()=>{loadTrace(testTrace,'');startReplay();};
$('modeBench').onclick=()=>{if(packagedBench)openSavedBench();else openDialog('device');};
$('file').onchange=async e=>{try{const f=e.target.files[0];if(!f)return;if(f.size>24000000)throw Error('File exceeds 24 MB.');const obj=parseFile(await f.text(),f.name);loadTrace(obj,'Opened '+obj.rows.length+' samples.',true);}catch(err){msg(err.message);}finally{e.target.value='';}};
function openSavedBench(){
 loadTrace(packagedBench,'',true);
 setCursor(packagedBench.rows.length-1);
}
$('savedBench').onclick=()=>{closeDialog($('choices'));openSavedBench();};
function benchStart(method,bootId,kind){
 boot=bootId;latestSeq=-1;lastArrival=0;live=method;wifiPhase='';pendingConnection=false;
 loadTrace({title:kind,kind:'bench',origin:kind+' · '+method+' · S3 GPIO4, device timestamps and 12-bit ADC counts. Input selected by operator.',rows:[]},'Sampling off-body · Stop capture to inspect, save or export.');
 if(kind==='Electrode input'){
  trace.input='electrode-input';
  trace.origin='Gravity electrode input · Wi-Fi · GPIO4, device timestamps and raw 12-bit ADC counts. Lead contact is not electronically reported.';
  msg('Recording the electrode input.');
 }
}
function accept(batch,tag){
 if(tag!==generation||!live)return;
 for(const r of batch){
  if(!Array.isArray(r)||r.length!==3||!r.every(Number.isSafeInteger)||r[0]<0||r[1]<0||r[2]<0||r[2]>4095)throw Error('Malformed device sample.');
  if(r[0]<=latestSeq)continue;
  if(trace.rows.length&&r[1]/1e6<=trace.rows.at(-1)[1])throw Error('Device time discontinuity. Capture was stopped.');
  if(trace.rows.length>=LIMIT){void stopCapture('Capture limit reached. Save this recording to continue.');return;}
  trace.rows.push([r[0],r[1]/1e6,r[2]]);latestSeq=r[0];lastArrival=performance.now();
 }
 if(trace.rows.length){cursor=trace.rows.length-1;viewStart=Math.max(trace.rows[0][1],current()[1]-windowSeconds);dirty=true;qualityDirty=true;}
}
async function stopCapture(note){
 ++generation;const reader=serialReader,writer=serialWriter,port=serialPort;const prior=controller;
 if(!note&&wifiPhase)note='Stopped during Wi-Fi recovery. The take ends at the last received device time.';
 live=null;wifiPhase='';pendingConnection=Boolean(port);dirty=true;controller=null;serialReader=null;serialWriter=null;serialPort=null;boot='';wireBuffer='';
 if(prior)prior.abort();
 if(writer){try{await writer.write(new TextEncoder().encode('END\n'));}catch{}try{writer.releaseLock();}catch{}}
 if(reader){try{await reader.cancel();}catch{}try{reader.releaseLock();}catch{}}
 if(port){try{await port.close();}catch{}}
 pendingConnection=false;dirty=true;qualityDirty=true;msg(note||'Capture stopped. The last received samples are ready to inspect.');
}
function cleanBoot(id){if(typeof id!=='string'||!id.length||id.length>100)throw Error('Unexpected device identifier.');return id;}
function boardPage(){return typeof location!=='undefined'&&location.protocol==='http:'&&location.hostname==='192.168.4.1';}
function bufferSeconds(buffer){
 if(!buffer||!Number.isSafeInteger(buffer.samples)||!Number.isSafeInteger(buffer.period_us)||
   buffer.samples<=0||buffer.period_us<=0)return 0;
 const seconds=buffer.samples*buffer.period_us/1e6;
 return Number.isFinite(seconds)&&seconds<=600?seconds:0;
}
async function wifiConnect(fromNow=false,input='Bench electrical input'){
 if(location.protocol!=='http:'||location.hostname!=='192.168.4.1'){msg('Join the S3 network, then open http://192.168.4.1 on that device and choose Use board Wi-Fi.');return;}
 const tag=++generation,kind=fromNow?input:$('inputKind').value;
 const wait=ms=>new Promise(resolve=>setTimeout(resolve,ms));
 let interruptedAt=null,retryDelay=200,retryWindow=30000;
 const timeoutNote=()=>'Wi-Fi unavailable for '+(retryWindow/1000)+' seconds. The received samples are ready to export.';
 pendingConnection=true;dirty=true;msg('Waiting for the S3…');
 while(tag===generation){
  const startHere=fromNow&&!live;
  const path=startHere?'/cursor':'/samples?after='+(live?latestSeq:-1);
  const began=performance.now();
  const budget=interruptedAt===null?retryWindow:retryWindow-(began-interruptedAt);
  if(budget<=0){await stopCapture(timeoutNote());return;}
  const request=new AbortController();controller=request;const timer=setTimeout(()=>request.abort(),Math.min(3500,budget));
  let resp,body;
  try{
   resp=await fetch(path,{signal:request.signal,cache:'no-store'});
   if(!resp.ok)throw Error('Device returned '+resp.status);
   body=await resp.text();
  }catch(error){
   if(tag!==generation)return;
   const transient=!resp||resp.ok||resp.status>=500||resp.status===408||resp.status===429;
   if(!live||!transient){await stopCapture('Wi-Fi acquisition stopped. '+error.message);return;}
   interruptedAt??=began;
   const remaining=retryWindow-(performance.now()-interruptedAt);
   if(remaining<=0){await stopCapture(timeoutNote());return;}
   wifiPhase='reconnecting';dirty=true;
   msg('Reconnecting to the same board. Stop capture at any time to keep the received samples.');
   clearTimeout(timer);
   await wait(Math.min(retryDelay,remaining));
   retryDelay=Math.min(1000,retryDelay*2);
   continue;
  }finally{clearTimeout(timer);}
  if(tag!==generation)return;
  try{
   const data=JSON.parse(body);
   if(!Array.isArray(data.samples)||data.samples.length>1024||!Number.isSafeInteger(data.next)||data.next<0)throw Error('Unsupported device response.');
   const id=cleanBoot(data.boot);
   if(!live){
    benchStart('Wi-Fi',id,kind);
    retryWindow=Math.max(30000,Math.ceil(bufferSeconds(data.buffer)+10)*1000);
   }
   if(boot!==id){await stopCapture('The S3 restarted. The previous capture is preserved. Reconnect to begin a new run.');return;}
   if(startHere){trace.expectedFirst=data.next;latestSeq=data.next-1;}
   else accept(data.samples,tag);
   if(tag!==generation)return;
   const behind=latestSeq+1<data.next;
   if(behind&&!data.samples.length)throw Error('Device reported a backlog without returning samples.');
   if(behind){wifiPhase='catching up';dirty=true;msg('Reading buffered samples from the board.');}
   else if(wifiPhase){
    wifiPhase='';dirty=true;
    const rows=trace.rows;
    const missing=rows.length?latestSeq-(trace.expectedFirst??rows[0][0])+1-rows.length:0;
    msg(missing?'Back at live speed. '+missing.toLocaleString('en')+' samples missing in this take.':'Back at live speed. All sample numbers accounted for.');
   }
   interruptedAt=null;retryDelay=200;
   if(!startHere&&!behind){
    const delay=kind==='Electrode input'&&document.visibilityState==='visible'?Math.max(0,20-(performance.now()-began)):90;
    await wait(delay);
   }
  }catch(error){
   if(tag===generation)await stopCapture('Wi-Fi data error. '+error.message+' The received samples are preserved.');
   return;
  }
 }
}
async function usbConnect(){
 if(!navigator.serial){msg('USB serial requires desktop Chrome or Edge on localhost or another secure context. Wi-Fi works from the S3 page.');return;}
 const tag=++generation,kind=$('inputKind').value;pendingConnection=true;dirty=true;let timer=null;
 try{
  const port=await navigator.serial.requestPort();await port.open({baudRate:115200,bufferSize:65536});serialPort=port;
  serialReader=port.readable.getReader();serialWriter=port.writable.getWriter();let reader=serialReader;const writer=serialWriter;
  let discardPartial=false,overruns=0;
  const command=new TextEncoder().encode('BEGIN\n');
  await writer.write(command);let ping=setInterval(()=>{if(tag!==generation||live){clearInterval(ping);return;}writer.write(command).catch(()=>{});},950);
  timer=setTimeout(()=>{if(tag===generation&&!live)void stopCapture('No Studio firmware greeting from that port. Check the board, cable, and USB Serial setting.');},8000);
  const decoder=new TextDecoder();wireBuffer='';
  while(tag===generation){
   let part;
   try {part=await reader.read();}
   catch(error){
    if(tag!==generation)return;
    if(!port.readable||!/overrun|overflow/i.test(error.name+' '+error.message)||++overruns>8)throw error;
    reader.releaseLock();reader=port.readable.getReader();serialReader=reader;
    wireBuffer='';discardPartial=true;
    if(!live)await writer.write(command);
    continue;
   }
   if(tag!==generation)return;if(part.done)throw Error('Serial port closed.');
   wireBuffer+=decoder.decode(part.value,{stream:true});if(wireBuffer.length>131072)throw Error('Invalid serial stream.');
   const lines=wireBuffer.split('\n');wireBuffer=lines.pop();const batch=[];
   if(discardPartial&&lines.length){lines.shift();discardPartial=false;}
   for(let line of lines){
    line=line.trim();
    if(line.startsWith('#boot,')){
     const id=cleanBoot(line.slice(6));
     if(live&&boot!==id)throw Error('The S3 restarted. Reconnect to start a new run.');
     if(!live){benchStart('USB',id,kind);clearTimeout(timer);clearInterval(ping);}
    }else if(live&&/^\d+,\d+,\d+$/.test(line))batch.push(line.split(',').map(Number));
   }
   if(batch.length)accept(batch,tag);
  }
 }catch(e){if(tag===generation)await stopCapture('USB acquisition stopped. '+(e.message||'Connection lost.'));}
 finally{clearTimeout(timer);}
}
$('connect').onclick=()=>{if(live){void stopCapture();return;}openDialog('device');};
$('quickRecord').onclick=()=>{if(!live&&!pendingConnection)void wifiConnect(true);};
$('wifi').onclick=()=>{closeDialog($('device'));void wifiConnect();};
$('usb').onclick=()=>{closeDialog($('device'));void usbConnect();};
window.addEventListener('resize',()=>dirty=true);
BeatInspector.bind();
function setFocusView(active){
 document.body.classList.toggle('focus-view',active);
 $('focusView').textContent=active?'Exit focus':'Focus view';
 $('focusView').setAttribute('aria-pressed',String(active));
 dirty=true;
}
$('focusView').onclick=()=>setFocusView(!document.body.classList.contains('focus-view'));
window.addEventListener('keydown',e=>{
 if(typeof PadsRecorder!=='undefined'&&PadsRecorder.visible())return;
 if(e.defaultPrevented||e.repeat||e.ctrlKey||e.metaKey||e.altKey||document.querySelector('dialog[open]')||e.target?.isContentEditable||/^(INPUT|SELECT|TEXTAREA)$/.test(e.target?.tagName))return;
 const active=document.body.classList.contains('focus-view');
 if(e.key.toLowerCase()==='f'){e.preventDefault();setFocusView(!active);}
 if(e.key==='Escape'&&active){e.preventDefault();setFocusView(false);}
});
const savedData=$('bench-recording')?.textContent;
if(savedData){
 try{
  const saved=parseFile(JSON.parse(savedData),'Saved bench run');
  if(saved.kind!=='bench')throw Error('The packaged recording is not a bench trace.');
  packagedBench=saved;$('savedBench').hidden=false;openSavedBench();
 }catch(err){msg('Could not open the packaged bench run. '+err.message);}
}else if(boardPage()){
 loadTrace({title:'GPIO4 · Ready to record',kind:'bench',origin:'ESP32-S3 · Board Wi-Fi · 12-bit ADC counts.',rows:[]},
   'Press Record via Wi-Fi to start a new bench take.');
}
requestAnimationFrame(tick);

// A two-second window of consecutive GPIO4 conversions in device time.
const SignalWindow = (() => {
  function inspect(input) {
    if (!input.length) return null;
    const end = input.at(-1)[1];
    let start = input.length - 1;
    while (start > 0 && end - input[start-1][1] <= 2.000001) start--;
    const steps = [];
    for (let i=start+1; i<input.length; i++) {
      const dt = input[i][1] - input[i-1][1];
      if (dt > 0 && input[i][0] === input[i-1][0]+1) steps.push(dt);
    }
    steps.sort((a,b)=>a-b);
    const period = steps.length ? steps[Math.floor(steps.length/2)] : 0;
    for (let i=input.length-1; i>start; i--) {
      const dt = input[i][1] - input[i-1][1];
      if (input[i][0] !== input[i-1][0]+1 || dt <= 0 || (period && dt > 1.75*period)) {
        start = i;
        break;
      }
    }
    const rows=input.slice(start), first=rows[0][1], span=end-first;
    const rate=rows.length>=3 && period ? 1/period : null;
    let lo=Infinity,hi=-Infinity,lowHits=0,highHits=0,meanTime=0,meanValue=0;
    for (const [,t,v] of rows) {
      lo=Math.min(lo,v);hi=Math.max(hi,v);lowHits+=Number(v===0);highHits+=Number(v===4095);
      meanTime+=t-first;meanValue+=v;
    }
    meanTime/=rows.length;meanValue/=rows.length;
    let xx=0,xy=0;
    for (const [,t,v] of rows) {
      const x=t-first-meanTime;xx+=x*x;xy+=x*(v-meanValue);
    }
    const slope=xx ? xy/xx : 0;
    const residual=(t,v)=>v-meanValue-slope*(t-first-meanTime);
    const ready=span>=1.95 && rows.length>=16;

    // A Hann window suppresses contributions from neighbouring frequencies.
    // Weight by elapsed time as the actual ADC clock has some jitter.
    function tone(hz) {
      if (!ready || !rate || rate<=2*hz+2) return null;
      let cosine=0,sine=0,total=0;
      for (let i=1;i<rows.length-1;i++) {
        const [,t,v]=rows[i], x=t-first;
        const weight=(1-Math.cos(2*Math.PI*x/span))*(rows[i+1][1]-rows[i-1][1]);
        const angle=2*Math.PI*hz*x, sample=weight*residual(t,v);
        cosine+=sample*Math.cos(angle);sine+=sample*Math.sin(angle);total+=weight;
      }
      return total ? 2*Math.hypot(cosine,sine)/total : null;
    }
    return {rows,first,end,span,ready,rate,lo,hi,rails:lowHits+highHits,lowHits,highHits,slope,residual,hz50:tone(50),hz60:tone(60)};
  }
  function quality(m){
    if(!m?.ready)return {label:'Gathering signal',detail:'Checking two seconds of continuous input.'};
    if(m.hi<=48)return {label:'Input near zero',detail:'Check the Gravity power and OUT connections.'};
    const span=m.hi-m.lo;
    const hz=(m.hz50??0)>=(m.hz60??0)?50:60,level=m['hz'+hz]??0;
    const strong=level>.18*span;
    if(m.rails){
      const limit=m.lowHits&&m.highHits?'0 and 4095':m.lowHits?'0':'4095';
      return {label:'ADC limit reached',detail:'Raw input hit '+limit+' on '+m.rails+' of '+m.rows.length+' samples.'+(strong?' Strong '+hz+' Hz interference is also present.':'')};
    }
    if(span<24)return {label:'Small input range',detail:'Check the board’s R/L lead indicators.'};
    if(strong)return {label:hz+' Hz interference',detail:'Measured hum '+Math.round(level)+' counts peak. Check the lead indicators and route leads away from power cables.'};
    return {label:'Input varying',detail:'Watch for repeatable peaks with the leads still.'};
  }
  // A narrow, causal notch for the waveform and rate detector. Raw rows stay intact.
  function lineDisplay(rows,hz,period){
    if(![50,60].includes(hz)||!(period>0)||1/period<=2*hz+4)return null;
    const angle=2*Math.PI*hz*period,alpha=Math.sin(angle)/(2*(hz/4));
    const b0=1/(1+alpha),b1=-2*Math.cos(angle)*b0,a2=(1-alpha)*b0;
    let x1=0,x2=0,y1=0,y2=0,previous=null;
    return rows.map(row=>{
      const x=row[2];
      if(!previous||row[0]!==previous[0]+1||row[1]-previous[1]>1.75*period)x1=x2=y1=y2=x;
      const y=b0*(x+x2)+b1*(x1-y1)-a2*y2;
      x2=x1;x1=x;y2=y1;y1=y;previous=row;
      return y;
    });
  }
  return {inspect,quality,lineDisplay};
})();
if (typeof module!=='undefined' && module.exports) module.exports=SignalWindow;

const SignalPreview = (() => {
  const dialog=$('signalDialog');
  let token=0,pollTimer=null,staleTimer=null,lostTimer=null,request=null,wireless=false,detrended=false;
  let rows=[],bootId='',storage='',lastArrival=0,measurement=null,lastStatus='',nextInspection=0,periodSeconds=.005;
  let homeListener=null;
  let seekLatest=false,skipped=0;
  const number=(v,places=1)=>v===null?'—':v.toFixed(places);

  function draw() {
    if(!dialog.open)return;
    const canvas=$('previewWave'),box=canvas.getBoundingClientRect();
    if(box.width<2||box.height<2)return;
    const dpi=Math.min(window.devicePixelRatio||1,3);
    canvas.width=Math.round(box.width*dpi);canvas.height=Math.round(box.height*dpi);
    const g=canvas.getContext('2d'),w=box.width,h=box.height;
    g.setTransform(dpi,0,0,dpi,0,0);g.fillStyle='#0a1823';g.fillRect(0,0,w,h);
    const left=41,right=w-11,top=12,bottom=h-12;
    const m=measurement,values=m?m.rows.map(([,t,v])=>detrended?m.residual(t,v):v):[];
    let lo=0,hi=1;
    if(values.length){
      lo=Infinity;hi=-Infinity;
      for(const v of values){lo=Math.min(lo,v);hi=Math.max(hi,v);}
      lo=Math.floor(lo);hi=Math.ceil(hi);
      if(detrended){const extent=Math.max(Math.abs(lo),Math.abs(hi),1);lo=-extent;hi=extent;}
      else if(lo===hi){lo=Math.max(0,lo-1);hi=Math.min(4095,hi+1);}
    }
    g.strokeStyle='#223b45';g.lineWidth=1;g.beginPath();
    for(let i=0;i<=8;i++){const x=left+(right-left)*i/8;g.moveTo(x,top);g.lineTo(x,bottom);}
    for(let i=0;i<=4;i++){const y=top+(bottom-top)*i/4;g.moveTo(left,y);g.lineTo(right,y);}
    g.stroke();
    if(!m)return;
    g.fillStyle='#b3c9cf';g.font='11px monospace';g.textAlign='right';
    for(const [value,y] of [[hi,top+4],[(lo+hi)/2,(bottom+top)/2+4],[lo,bottom]])g.fillText(String(Math.round(value)),left-6,y);
    // Keep the time scale fixed while new data fills the two-second window.
    g.strokeStyle=detrended?'#b8a9ff':'#78efd1';g.lineWidth=1.65;g.beginPath();
    const x=t=>right-(m.end-t)/2*(right-left),y=v=>bottom-(v-lo)/(hi-lo)*(bottom-top);
    for(let i=0;i<values.length;i++){const px=x(m.rows[i][1]),py=y(values[i]);if(i)g.lineTo(px,py);else g.moveTo(px,py);}
    g.stroke();g.fillStyle=g.strokeStyle;g.beginPath();g.arc(right,y(values.at(-1)),2.4,0,2*Math.PI);g.fill();
  }
  function paint(status='') {
    lastStatus=status;
    if(homeListener){homeListener(measurement,status,bootId,rows,skipped);return;}
    const m=measurement,stalled=Boolean(status);
    const state=status || (!m?'Waiting for samples':m.rails?'ADC limit reached':!m.ready?'Filling two-second window':m.lo===m.hi?'Flat input':'Continuous samples');
    $('previewState').textContent=state;
    $('previewState').dataset.alert=String(stalled||Boolean(m&&(m.rails||m.ready&&m.lo===m.hi)));
    $('previewClock').textContent=m?'Device '+m.end.toFixed(3)+' s · #'+m.rows.at(-1)[0]:'';
    $('previewUnit').textContent=detrended?'Detrended · ADC counts':'Raw · ADC counts';
    $('previewAxis').textContent=detrended?'Linear baseline removed':'Unfiltered input';
    $('previewSpan').textContent=m?m.span.toFixed(2)+' s · '+m.rows.length+' samples':'2 s window';
    $('previewRaw').setAttribute('aria-pressed',String(!detrended));
    $('previewTrend').setAttribute('aria-pressed',String(detrended));
    $('previewRange').textContent=m?m.lo+'–'+m.hi:'—';
    $('previewRails').textContent=m?String(m.rails):'—';
    $('previewRails').dataset.alert=String(Boolean(m?.rails));
    $('previewSlope').textContent=number(m?.ready?m.slope:null);
    $('preview50').textContent=number(m?.hz50??null);
    $('preview60').textContent=number(m?.hz60??null);
    $('previewRate').textContent=number(m?.rate??null);
    $('previewHistory').textContent=wireless?storage:'Saved ADC samples · device time';
    $('previewRecord').disabled=!wireless||!m||stalled;
    draw();
  }
  function clearStream(){
    clearTimeout(staleTimer);clearTimeout(lostTimer);
    rows=[];measurement=null;lastArrival=0;nextInspection=0;skipped=0;seekLatest=false;
  }
  function markQuiet(id){
    if(id!==token||!lastArrival)return;
    const age=performance.now()-lastArrival;
    if(age>=1490)paint('Link interrupted · retrying');
    else if(age>=390)paint('Feed delayed · holding');
  }
  function watchArrival(id){
    clearTimeout(staleTimer);clearTimeout(lostTimer);
    staleTimer=setTimeout(()=>markQuiet(id),document.visibilityState==='hidden'?1000:400);
    lostTimer=setTimeout(()=>markQuiet(id),1500);
  }
  function stop() {
    token++;clearTimeout(pollTimer);pollTimer=null;request?.abort();request=null;homeListener=null;
    clearStream();bootId='';storage='';
  }
  async function poll(id) {
    if(id!==token||(!dialog.open&&!homeListener))return;
    const active=new AbortController();request=active;
    const started=performance.now();let fresh=false,catchingUp=false;
    const timer=setTimeout(()=>active.abort(),1500);
    try{
      const after=seekLatest?-1:(rows.at(-1)?.[0]??-1);
      const response=await fetch('/samples?after='+after,{signal:active.signal,cache:'no-store'});
      if(!response.ok)throw Error('Board unavailable');
      const data=await response.json();
      if(id!==token)return;
      const incoming=cleanBoot(data.boot);
      if(!Array.isArray(data.samples)||data.samples.length>1024||!Number.isSafeInteger(data.next)||data.next<0)throw Error('Invalid board response');
      if(bootId&&incoming!==bootId){clearStream();storage='';bootId=incoming;paint('Board restarted · reconnecting');}
      bootId=incoming;
      if(data.buffer){
        const seconds=bufferSeconds(data.buffer),memory=data.buffer.memory;
        if(seconds)periodSeconds=data.buffer.period_us/1e6;
        storage=seconds?'Board buffer · '+Number(seconds.toFixed(2))+' s'+(['PSRAM','internal'].includes(memory)?' · '+memory:''):'';
      }
      const behind=data.samples.length>0&&data.samples.at(-1)[0]<data.next-1;
      if(behind&&after>=0&&(data.next-after)*periodSeconds>10){
        // The lost time exceeds the viewport. Ask for the current edge; count the actual sequence gap on receipt.
        seekLatest=true;catchingUp=true;paint('Returning to live input');return;
      }
      let prior=rows.at(-1);const additions=[];
      for(const item of data.samples){
        if(!Array.isArray(item)||item.length!==3||!item.every(Number.isSafeInteger))throw Error('Invalid sample');
        const [seq,us,value]=item;
        if(seq<0||us<0||value<0||value>4095||seq>=data.next)throw Error('Invalid sample');
        if(prior&&seq<=prior[0])continue;
        if(prior&&us/1e6<=prior[1])throw Error('Invalid device clock');
        const row=[seq,us/1e6,value];additions.push(row);prior=row;
      }
      seekLatest=false;
      let prev=rows.at(-1);
      for(const row of additions){
        if(prev){
          const gap=row[0]-prev[0]-1;skipped+=gap;
          if(gap||row[1]-prev[1]>1.75*periodSeconds)nextInspection=0;
        }
        prev=row;
      }
      if(additions.length)rows=rows.concat(additions);
      if(rows.length)rows=rows.slice(atOrAfter(rows,rows.at(-1)[1]-(homeListener?10:2.05)));
      if(behind){
        catchingUp=true;paint('Catching up · holding');return;
      }
      if(additions.length){
        lastArrival=performance.now();
        if(!measurement||lastArrival>=nextInspection){
          measurement=SignalWindow.inspect(rows);nextInspection=lastArrival+220;
        }
        if(homeListener)watchArrival(id);
        fresh=true;paint();
      }else if(lastArrival){
        fresh=performance.now()-lastArrival<400;markQuiet(id);
      }
    }catch{
      if(id===token){if(lastArrival)markQuiet(id);else paint('Connecting · retrying');}
    }finally{
      clearTimeout(timer);
      if(id===token){
        request=null;
        // Pace request starts. Never queue requests or add a full delay to a slow response.
        const visible=document.visibilityState==='visible';
        const delay=catchingUp?0:homeListener&&fresh?(visible?Math.max(0,25-(performance.now()-started)):500):120;
        pollTimer=setTimeout(()=>poll(id),delay);
      }
    }
  }
  function open() {
    if(live||pendingConnection)return;
    stop();stopPlay();wireless=boardPage();detrended=false;
    $('signalTitle').textContent=wireless?'Signal preview':'Signal inspection';
    $('previewOrigin').textContent=wireless?'LIVE GPIO4 · PREVIEW ONLY':'SAVED GPIO4 · ADC COUNTS';
    $('previewRecord').hidden=!wireless;
    openDialog('signalDialog');
    if(wireless){paint();void poll(token);}
    else{
      const data=trace.rows;
      if(trace.kind==='bench'&&data.length){
        const until=Math.max(data[0][1]+2,current()?.[1]??data[0][1]);
        const last=atOrAfter(data,until+.0000001);
        measurement=SignalWindow.inspect(data.slice(atOrAfter(data,until-2.01),last));
      }
      paint();
    }
  }
  $('previewSignal').onclick=open;
  $('previewRaw').onclick=()=>{detrended=false;paint(lastStatus);};
  $('previewTrend').onclick=()=>{detrended=true;paint(lastStatus);};
  $('previewClose').onclick=()=>{stop();closeDialog(dialog);};
  dialog.addEventListener('close',()=>{if(!dialog.open)stop();});
  $('previewRecord').onclick=()=>{
    if(!wireless||!measurement||live||pendingConnection)return;
    stop();closeDialog(dialog);void wifiConnect(true);
  };
  window.addEventListener('resize',draw);
  return {
    startHome(listener){stop();homeListener=listener;wireless=true;paint();void poll(token);},
    stopHome(){if(homeListener)stop();}
  };
})();

// Estimate from recent, consecutive ADC readings. Contact is not available on GPIO4.
function electrodeRate(rows, inspection=null, lineHz=0) {
  const waiting = hint => ({bpm:null,hint});
  if (!rows.length) return waiting('Waiting for readings');
  let recent = rows.slice(atOrAfter(rows, rows.at(-1)[1] - 10));
  const period = describe(recent,false).period;
  if (!period) return waiting('Collecting readings');
  for (let i=recent.length-1; i>0; i--) {
    const step=recent[i][1]-recent[i-1][1];
    if (recent[i][0]!==recent[i-1][0]+1 || step<=0 || step>1.75*period) {
      recent=recent.slice(i); break;
    }
  }
  const window=inspection??SignalWindow.inspect(recent);
  if (!window?.ready) return waiting('Collecting continuous signal');
  if (window.hi<=48) return waiting('Input near zero · check OUT and GND');
  const clipped=recent.filter(row=>row[2]===0||row[2]===4095);
  if (window.rails>window.rows.length*.02 || clipped.length>recent.length*.02)
    return waiting('Input reaches ADC limit');
  if (recent.at(-1)[1]-recent[0][1]<5) return waiting('Collecting five seconds of signal');

  let signal=recent, inspected=window;
  if (lineHz) {
    const values=SignalWindow.lineDisplay(recent,lineHz,period);
    if (!values) return waiting('Sample rate too low for the selected filter');
    // Ignore startup ringing when the sliding analysis window starts.
    const start=atOrAfter(recent,recent[0][1]+.65);
    signal=recent.slice(start).map(([seq,t],i)=>[seq,t,values[start+i]]);
    inspected=SignalWindow.inspect(signal);
  }
  // A single noise spike can give a disconnected input a large min-to-max range.
  const levels=inspected.rows.map(row=>row[2]).sort((a,b)=>a-b);
  const middle=levels[Math.floor(levels.length/2)];
  if (middle<=48 || middle>=4095-48) return waiting('Baseline near ADC limit · check OUT and GND');
  const span=levels[Math.floor((levels.length-1)*.99)]-levels[Math.floor((levels.length-1)*.01)];
  if (span<24) return waiting(lineHz?'Small signal after filtering':'Small signal range');
  const dominant=(inspected.hz50??0)>=(inspected.hz60??0)?50:60;
  if ((inspected['hz'+dominant]??0)>.18*span)
    return waiting(dominant===lineHz?'Line interference remains':dominant+' Hz hum · try the '+dominant+' Hz filter');

  if (clipped.length) {
    // Never form an interval through a clipped excursion. Keep original sequence
    // numbers so Rhythm.measure treats the clean runs as separate segments.
    let nextClip=0;
    const before=signal.length;
    signal=signal.filter(([,t])=>{
      while (nextClip<clipped.length && clipped[nextClip][1]<t-.25) nextClip++;
      return nextClip===clipped.length || clipped[nextClip][1]>t+.20;
    });
    if (signal.length<.75*before) return waiting('Too much clipping for a beat estimate');
  }
  const result=Rhythm.measure(signal,period,false);
  if (result.bpm===null || result.accepted<4)
    return waiting(result.reason==='spread'?'Beat spacing inconsistent':'Waiting for four clean beat intervals');
  const acceptedPairs=result.pairs.filter(pair=>pair.inRange),lastPair=acceptedPairs.at(-1);
  if (!lastPair || recent.at(-1)[1]-lastPair.end>Math.max(1.2,1.8*result.intervalMs/1000))
    return waiting('Waiting for a fresh beat');
  const peaks=new Set();
  for(const pair of acceptedPairs){peaks.add(pair.start);peaks.add(pair.end);}
  return {bpm:result.bpm,intervalMs:result.intervalMs,peaks:[...peaks],
    hint:result.accepted+' beat intervals'+(lineHz?' · '+lineHz+' Hz filter':' · raw')};
}

function electrodeScale(low,high,full,fine=false) {
  if(full)return [0,4095];
  // Tiny changes near ground should occupy only a small part of the scope.
  const span=Math.min(4095,Math.max(fine?64:256,Math.ceil(1.2*(high-low))));
  const bottom=Math.max(0,Math.min(4095-span,Math.floor((high+low-span)/2)));
  return [bottom,bottom+span];
}

const PadsRecorder = (() => {
  let home=false, active=false, attempt=0, startingTrace=null, held=null, exported=false,reviewing=false;
  let previewRows=[], previewStatus='', note='', lastEstimate=0, blockedAtStop=false;
  let estimate={bpm:null,hint:'Waiting for readings'};
  let previewEstimate={bpm:null,hint:'Waiting for live samples'},lastPreviewEstimate=-Infinity,previewBoot='';
  let previewInspection=null,recordInspection=null,previewSkipped=0;
  let sweep=false,focusInWindow=false;
  const visible=()=>home;
  const onBoard=()=>boardPage();
  const ownTrace=()=>trace!==startingTrace && trace.input==='electrode-input';
  const rateFor=(rows,inspection)=>electrodeRate(rows,inspection,Number($('padsFilter').value));

  function chart(rows, message, rate, frozen) {
    const canvas=$('padsWave'),box=canvas.getBoundingClientRect();
    if (box.width<1||box.height<1) return;
    const w=box.width,h=box.height,ratio=Math.min(devicePixelRatio||1,3);
    if (canvas.width!==Math.round(w*ratio)||canvas.height!==Math.round(h*ratio)) {
      canvas.width=Math.round(w*ratio);canvas.height=Math.round(h*ratio);
    }
    const g=canvas.getContext('2d'),left=39,right=w-16,top=18,bottom=h-30,span=10;
    g.setTransform(ratio,0,0,ratio,0,0);g.clearRect(0,0,w,h);
    g.lineWidth=1;g.strokeStyle='#123037';g.beginPath();
    for(let i=1;i<50;i++){if(i%5===0)continue;const x=left+(right-left)*i/50;g.moveTo(x,top);g.lineTo(x,bottom);}
    for(let i=1;i<20;i++){if(i%5===0)continue;const y=top+(bottom-top)*i/20;g.moveTo(left,y);g.lineTo(right,y);}
    g.stroke();g.strokeStyle='#234952';g.beginPath();
    for(let i=0;i<=10;i++){const x=left+(right-left)*i/10;g.moveTo(x,top);g.lineTo(x,bottom);}
    for(let i=0;i<=4;i++){const y=top+(bottom-top)*i/4;g.moveTo(left,y);g.lineTo(right,y);}
    g.stroke();g.font='11px Consolas,monospace';g.fillStyle='#a2b9c2';g.textAlign='center';
    for(let i=0;i<=10;i+=2){
      const label=sweep?(i===10?'10 s':String(i)):(i===10?'0 s':'−'+(10-i));
      g.fillText(label,left+(right-left)*i/10,h-8);
    }
    if(!rows.length){
      $('padsRange').textContent='Signal range —';$('padsCoverage').textContent='0.0 / 10 s';
      $('padsCadence').textContent='—';$('padsPeakKey').hidden=true;
      g.fillText(message,(left+right)/2,(top+bottom)/2);return;
    }
    const end=rows.at(-1)[1];
    const tail=rows.slice(atOrAfter(rows,end-span));
    const coverage=end-tail[0][1];
    $('padsCoverage').textContent=coverage>=9.98?'10 s window':coverage.toFixed(1)+' / 10 s';
    let lo=4095,hi=0;for(const r of tail){lo=Math.min(lo,r[2]);hi=Math.max(hi,r[2]);}
    $('padsRange').textContent=lo+'–'+hi+' counts · '+(hi-lo)+' peak-to-peak';
    const scale=$('padsScale').value;
    [lo,hi]=electrodeScale(lo,hi,scale==='full',scale==='fine');
    g.textAlign='right';
    for(let i=0;i<=4;i++){g.fillText(String(Math.round(hi-(hi-lo)*i/4)),left-6,top+(bottom-top)*i/4+(i===4?0:4));}
    const recent=tail.slice(-65),cadence=describe(recent,false),dt=cadence.period;
    $('padsCadence').textContent=!frozen&&recent.length>=8&&!cadence.gaps&&dt?String(Math.round(1/dt)):'—';
    const selected=Number($('padsFilter').value),filtered=SignalWindow.lineDisplay(tail,selected,dt);
    if(selected)$('padsGaps').textContent+=' · '+(filtered?selected+' Hz trace + BPM':'filter unavailable');
    const xpos=t=>left+(right-left)*(sweep?t%span:span-(end-t))/span;
    const ypos=v=>bottom-(v-lo)/(hi-lo)*(bottom-top);
    const visibleAt=t=>t>=tail[0][1]&&t<=end&&(!sweep||end-t<span-.2);
    const head=xpos(end),tip=ypos(filtered?filtered.at(-1):tail.at(-1)[2]);
    if(sweep&&!frozen){
      g.strokeStyle='#528d80';g.lineWidth=1;g.beginPath();g.moveTo(head,top);g.lineTo(head,bottom);g.stroke();
    }
    g.save();g.beginPath();g.rect(left,top,right-left,bottom-top);g.clip();
    g.strokeStyle=frozen?'#7f99a3':'#82f5cd';g.lineWidth=1.65;g.lineJoin='round';g.beginPath();
    let previous=null,previousX=0;
    for(let i=0;i<tail.length;i++){
      const row=tail[i];
      const [seq,t,v]=row;
      if(!visibleAt(t)){previous=null;continue;}
      const x=xpos(t),y=ypos(filtered?filtered[i]:v);
      if(!previous||x<previousX||seq!==previous[0]+1||(dt&&t-previous[1]>1.75*dt))g.moveTo(x,y);
      else g.lineTo(x,y);
      previous=row;previousX=x;
    }
    g.stroke();g.restore();
    const peaks=(rate.peaks??[]).filter(visibleAt);
    $('padsPeakKey').hidden=!peaks.length;
    if(peaks.length){
      g.fillStyle='#c8baff';g.beginPath();
      for(const t of peaks){const x=xpos(t);g.moveTo(x-3,top-8);g.lineTo(x+3,top-8);g.lineTo(x,top-3);g.closePath();}
      g.fill();
    }
    if(!frozen&&tip>=top&&tip<=bottom){
      g.fillStyle='rgba(127,255,210,.16)';g.beginPath();g.arc(head,tip,6,0,2*Math.PI);g.fill();
      g.fillStyle='#c5ffe9';g.beginPath();g.arc(head,tip,2.5,0,2*Math.PI);g.fill();
    }
  }
  function paint(){
    if(!home)return;
    const board=onBoard(),take=active?(ownTrace()?trace:null):(reviewing?held:null),recorded=take?.rows??[];
    const stale=active?(Boolean(wifiPhase)||Boolean(recorded.length&&performance.now()-lastArrival>1500)):(!reviewing&&Boolean(previewStatus));
    const rows=active||reviewing?recorded:previewRows,r=rows.at(-1);
    let state='Join board Wi-Fi',tone='wait';
    if(board){
      state=active?(stale?(wifiPhase||'Stream stale'):r?'Recording':'Starting recording'):
        reviewing?'Stopped':previewStatus||(!r?'Waiting for board':'Live preview');
      tone=reviewing?'held':active&&!stale?'record':r&&!stale?'ready':'wait';
    }
    $('padsState').textContent=state;$('padsState').dataset.tone=tone;
    $('padsLink').textContent=board?'ESP32-S3 · Board Wi-Fi':'Desktop viewer';
    $('padsLink').dataset.status=board&&!reviewing?(r&&!stale?'receiving':'waiting'):'';
    $('padsRecord').hidden=!board;$('padsBoardRecord').hidden=board;$('padsBoardLive').hidden=board;
    $('padsRecord').textContent=active?'Stop':reviewing?'Record again':'Record';
    $('padsRecord').dataset.stop=String(active);$('padsTools').disabled=active;
    $('padsSave').hidden=active||!held?.rows.length;
    $('padsSave').textContent=reviewing?'Save CSV':'Save last CSV';
    $('padsResume').hidden=active||!reviewing;
    $('padsAdc').textContent=r&&!stale?String(r[2]):'—';
    $('padsTime').textContent=r?(stale?'Last device ':'Device ')+r[1].toFixed(3)+' s · #'+r[0]:'Device time —';
    $('padsCount').textContent=recorded.length.toLocaleString('en');
    $('padsDuration').textContent=(recorded.length?recorded.at(-1)[1]-recorded[0][1]:0).toFixed(1)+' s recorded';
    const missing=recorded.length?recorded.at(-1)[0]-(take.expectedFirst??recorded[0][0])+1-recorded.length:0;
    $('padsGaps').textContent='ADC counts'+(Number($('padsFilter').value)?'':' · raw');
    $('padsDelivery').textContent=take?missing.toLocaleString('en')+' missing in take':previewRows.length||previewSkipped?previewSkipped.toLocaleString('en')+' skipped in preview':'';
    if(active&&r&&!stale&&performance.now()-lastEstimate>600){
      recordInspection=SignalWindow.inspect(recorded);estimate=rateFor(recorded,recordInspection);lastEstimate=performance.now();
    }
    const rate=stale||(!active&&reviewing&&blockedAtStop)?{bpm:null,hint:'Signal interrupted'}:
      (active||reviewing?estimate:previewEstimate);
    $('padsRate').textContent=rate.bpm===null?'—':rate.bpm.toFixed(1);
    $('padsInterval').textContent=rate.intervalMs?Math.round(rate.intervalMs)+' ms':'—';
    $('padsRateHint').textContent=rate.hint;
    const quality=stale?{label:'Waiting for fresh samples',detail:r?'The trace is held at its last device time.':''}:
      SignalWindow.quality(active||reviewing?recordInspection:previewInspection);
    $('padsQuality').textContent=r||stale?quality.label:'Waiting for samples';
    $('padsAdvice').textContent=r||stale?quality.detail:'';
    $('padsNote').textContent=note||(board?(active?'Recording raw input and device time.':'Live preview only. Press Record to keep a take.'):'Join the ESP32’s Pertzel-ECG Wi-Fi to open the live monitor.');
    chart(rows,board?(stale?'Waiting for fresh samples':'Waiting for the electrode input'):'Waiting for the board’s live signal',rate,stale);
  }
  function motion(useSweep){
    sweep=useSweep;
    $('padsRoll').setAttribute('aria-pressed',String(!sweep));
    $('padsSweep').setAttribute('aria-pressed',String(sweep));
    $('padsWave').setAttribute('aria-label',sweep?'Ten-second electrode sweep in raw ADC counts':'Ten-second rolling electrode waveform in raw ADC counts');
    paint();
  }
  function reflectSize(){
    const native=document.fullscreenElement===$('padsHome'),expanded=native||focusInWindow;
    $('padsHome').classList.toggle('is-expanded',expanded);
    document.body.classList.toggle('pads-maximized',focusInWindow);
    $('padsExpand').setAttribute('aria-pressed',String(expanded));
    $('padsExpandLabel').textContent=native?'Exit full screen':focusInWindow?'Exit focus':'Full screen';
    $('padsExpand').title=expanded?'Return to normal view (F or Esc)':'Expand the monitor (F)';
    paint();
  }
  async function toggleSize(){
    if(document.fullscreenElement===$('padsHome')){await document.exitFullscreen();return;}
    if(focusInWindow){focusInWindow=false;reflectSize();return;}
    try{await $('padsHome').requestFullscreen();}
    catch{focusInWindow=true;reflectSize();}
  }
  function previewOn(){
    if(!home||!onBoard()||active||reviewing)return;
    SignalPreview.startHome((m,status,boot,history,skipped)=>{
      if(boot!==previewBoot||!history.length)previewRows=[];
      if(m&&!status)previewRows=history;
      previewInspection=m;previewStatus=status;previewSkipped=skipped;
      if(!m||status){
        lastPreviewEstimate=-Infinity;
        previewEstimate={bpm:null,hint:status?'Waiting for fresh samples':'Waiting for live samples'};
      }else if(boot!==previewBoot||!m.ready||performance.now()-lastPreviewEstimate>=600){
        previewEstimate=rateFor(history,m);lastPreviewEstimate=performance.now();
      }
      previewBoot=boot;paint();
    });
  }
  function finish(id,interrupted=false){
    if(!active||id!==attempt)return;
    active=false;
    if(ownTrace()&&trace.rows.length){
      held=trace;reviewing=true;exported=false;blockedAtStop=interrupted;
      recordInspection=interrupted?null:SignalWindow.inspect(held.rows);
      estimate=interrupted?{bpm:null,hint:'Signal interrupted'}:rateFor(held.rows,recordInspection);
      note=interrupted?$('notice').textContent:'Recording stopped. Save CSV keeps the raw readings on this computer.';
    }else{
      note=$('notice').textContent||'No samples received. Check the board Wi-Fi and press Record again.';
      if(!held)estimate={bpm:null,hint:'Waiting for readings'};
    }
    paint();previewOn();
  }
  function record(){
    if(!onBoard()||active||live||pendingConnection)return;
    if(held&&!exported&&!window.confirm('Start another recording? The previous take has not been exported.'))return;
    SignalPreview.stopHome();previewRows=[];previewStatus='';startingTrace=trace;active=true;
    blockedAtStop=false;recordInspection=null;lastEstimate=-Infinity;estimate={bpm:null,hint:'Collecting continuous signal'};
    note='';const id=++attempt;paint();
    void wifiConnect(true,'Electrode input').finally(()=>finish(id,true));
  }
  async function stop(){
    if(!active)return;
    const id=attempt,interrupted=Boolean(wifiPhase)||(ownTrace()&&trace.rows.length>0&&performance.now()-lastArrival>1500);
    await stopCapture();finish(id,interrupted);
  }
  function screen(show){
    if(active||live||pendingConnection)return;
    const carrying=held?.rows.length&&!exported;
    home=show;document.body.classList.toggle('pads-view',show);
    history.replaceState(null,'',show?'#pads':'#studio');
    SignalPreview.stopHome();previewRows=[];previewStatus='';stopPlay();
    if(show){previewOn();paint();}else{dirty=true;if(carrying)msg('Your stopped recording is available in Live pads.');}
    window.scrollTo(0,0);
  }
  document.addEventListener('DOMContentLoaded',()=>{
    const start=location.hash==='#record-pads'&&onBoard();
    screen(location.hash!=='#studio');
    $('padsTools').onclick=async()=>{
      if(document.fullscreenElement===$('padsHome'))await document.exitFullscreen();
      focusInWindow=false;reflectSize();screen(false);
    };
    $('backToPads').onclick=()=>screen(true);
    $('padsRecord').onclick=()=>active?void stop():record();
    $('padsScale').onchange=paint;
    $('padsFilter').onchange=()=>{
      lastEstimate=-Infinity;lastPreviewEstimate=-Infinity;
      if(reviewing&&held&&!blockedAtStop)estimate=rateFor(held.rows,recordInspection);
      if(!active&&!reviewing&&!previewStatus&&previewRows.length)previewEstimate=rateFor(previewRows,previewInspection);
      paint();
    };
    $('padsRoll').onclick=()=>motion(false);$('padsSweep').onclick=()=>motion(true);
    $('padsExpand').onclick=toggleSize;
    document.addEventListener('fullscreenchange',reflectSize);
    document.addEventListener('keydown',e=>{
      if(!home||e.repeat||e.ctrlKey||e.metaKey||e.altKey||e.target.closest?.('select,input,textarea,[contenteditable="true"],dialog'))return;
      if(e.key.toLowerCase()==='f'){e.preventDefault();void toggleSize();}
      else if(e.key==='Escape'&&focusInWindow){focusInWindow=false;reflectSize();}
    });
    $('padsResume').onclick=()=>{
      if(active||!held)return;
      reviewing=false;note=exported?'':'Your previous take is available with Save last CSV.';
      previewOn();
    };
    $('padsSave').onclick=()=>{if(held&&!active){exportRecording(held);exported=true;note='CSV exported with raw values and device timestamps.';paint();}};
    window.addEventListener('resize',paint);
    if(start)record();
  });
  return {visible,paint};
})();

  </script>
</body>
</html>
)ECG_STUDIO";
