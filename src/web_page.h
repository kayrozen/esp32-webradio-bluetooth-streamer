// =============================================================================
//  The web panel (single page, no external resources — works offline in the
//  setup access point). Served from flash. Only the station search needs the
//  internet: the browser queries radio-browser.info itself.
// =============================================================================
#pragma once

#include <Arduino.h>

static const char WEB_PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#14151a" media="(prefers-color-scheme:dark)"><meta name="theme-color" content="#f4f0e7" media="(prefers-color-scheme:light)"><meta name="color-scheme" content="dark light">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Ctext y='.9em' font-size='90'%3E📻%3C/text%3E%3C/svg%3E">
<title>Préset</title>
<style>
/* Look taken from the Préset design: Broadcast Dark + terracotta, mono labels,
   hairlines. Light (follows the phone) is its warm-paper variant. No external
   font or file: the panel must work in the setup access point without internet. */
:root{color-scheme:dark light;
--sans:'Hanken Grotesk',system-ui,-apple-system,'Segoe UI',Roboto,sans-serif;
--mono:'IBM Plex Mono',ui-monospace,'SF Mono',Menlo,Consolas,monospace;
--head:var(--sans);--head-w:700;--head-ls:-.024em;
--bg:#14151a;--bg-2:#1b1d24;--field:#05060a;--fg:#f2f1ec;--fg-2:#b3b4ad;--fg-3:#8b8c84;
--line:rgba(242,241,236,.12);--line-strong:rgba(242,241,236,.24);
--acc:#e5734a;--acc-ink:#1a0f0a;--ok:#5bbf8a;--warn:#e8b04a;--bad:#e0584f}
@media(prefers-color-scheme:light){:root{
--head:'Spectral',Georgia,'Times New Roman',serif;--head-w:500;--head-ls:-.012em;
--bg:#f4f0e7;--bg-2:#ece6d9;--field:#fbf8f1;--fg:#1c1a15;--fg-2:#57534a;--fg-3:#6f6a5d;
--line:rgba(28,26,21,.14);--line-strong:rgba(28,26,21,.28);
--acc:#b4502a;--acc-ink:#f4f0e7;--ok:#1f7a4d;--warn:#8a5a00;--bad:#b3261e}}
*{box-sizing:border-box}
html{-webkit-text-size-adjust:100%;text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--fg);font:15.5px/1.5 var(--sans);-webkit-font-smoothing:antialiased;padding:0 env(safe-area-inset-right) env(safe-area-inset-bottom) env(safe-area-inset-left)}
::selection{background:var(--acc);color:var(--acc-ink)}
button,input,select,label{touch-action:manipulation;-webkit-tap-highlight-color:transparent}
a{color:var(--fg);border-bottom:1px solid var(--acc);text-decoration:none}
a:hover{color:var(--acc)}
header{position:sticky;top:0;z-index:5;background:color-mix(in srgb,var(--bg) 88%,transparent);-webkit-backdrop-filter:saturate(140%) blur(12px);backdrop-filter:saturate(140%) blur(12px);border-bottom:1px solid var(--line)}
.bar{max-width:780px;margin:auto;padding:12px 20px;display:flex;flex-wrap:wrap;gap:8px 14px;align-items:center}
.brand{display:flex;align-items:center;gap:11px;margin-right:auto;font:var(--head-w) 19px/1.1 var(--head);letter-spacing:var(--head-ls);margin-block:0}
.brand .dot{width:9px;height:9px;border-radius:50%;background:var(--acc);box-shadow:0 0 0 4px color-mix(in srgb,var(--acc) 22%,transparent)}
.chips{display:flex;flex-wrap:wrap;gap:6px;max-width:100%}
.chip{display:inline-flex;align-items:center;gap:7px;font:11.5px/1.3 var(--mono);letter-spacing:.05em;padding:4px 10px;border-radius:99px;background:var(--bg-2);border:1px solid var(--line);color:var(--fg-2);white-space:nowrap;overflow:hidden;text-overflow:ellipsis;max-width:100%}
.chip::before{content:'';width:7px;height:7px;border-radius:50%;background:var(--fg-3);flex:none}
.chip.ok::before{background:var(--ok)}.chip.warn::before{background:var(--warn)}.chip.bad::before{background:var(--bad)}
main{max-width:780px;margin:auto;padding:0 20px 48px;display:flex;flex-direction:column;counter-reset:sec}
section{padding:30px 0;border-top:1px solid var(--line)}
section:first-child,.banner+section{border-top:0}
h2{font:500 12px/1.4 var(--mono);letter-spacing:.16em;text-transform:uppercase;color:var(--fg-3);margin:0 0 16px;display:flex;align-items:center;gap:.9em;counter-increment:sec}
h2::before{content:counter(sec,decimal-leading-zero);color:var(--acc)}
h2::after{content:'';order:1;width:26px;height:1px;background:var(--line-strong);margin-right:-.3em}
h2.sub{counter-increment:none;margin-top:30px}
h2.sub::before{content:none}
h2 .msg{order:2;margin-left:auto;font-weight:400;letter-spacing:.02em;text-transform:none;font-size:12.5px}
.kicker{font:500 11px/1.4 var(--mono);letter-spacing:.16em;text-transform:uppercase;color:var(--fg-3);margin-bottom:10px}
label{display:block;margin:16px 0 6px;font:500 10.5px/1.4 var(--mono);letter-spacing:.1em;text-transform:uppercase;color:var(--fg-3)}
label.check{display:flex;align-items:center;gap:10px;font:inherit;letter-spacing:0;text-transform:none;color:var(--fg);font-size:.95em}
input,select{width:100%;padding:10px 12px;border:1px solid var(--line-strong);border-radius:8px;background:var(--field);color:var(--fg);font:inherit;min-width:0;transition:border-color .16s}
input:focus,select:focus{outline:none;border-color:var(--acc)}
input::placeholder{color:var(--fg-3)}
input[type=checkbox]{width:auto;flex:none;accent-color:var(--acc)}
input[type=range]{padding:0;accent-color:var(--acc);background:none;border:0}
button{padding:10px 15px;border:1px solid var(--line-strong);border-radius:7px;background:transparent;color:var(--fg);font:500 12px/1.2 var(--mono);letter-spacing:.05em;text-transform:uppercase;cursor:pointer;transition:border-color .16s,color .16s,background .16s}
button:hover{border-color:var(--acc);color:var(--acc)}
button:focus-visible,input:focus-visible,select:focus-visible,a:focus-visible{outline:2px solid var(--acc);outline-offset:2px}
button.pri{background:var(--acc);border-color:var(--acc);color:var(--acc-ink);font-weight:600}
button.pri:hover{filter:brightness(1.08);color:var(--acc-ink)}
button.danger{color:var(--bad)}
button.danger:hover{border-color:var(--bad);color:var(--bad)}
button.icon{padding:8px 11px;line-height:1;font-size:1em;text-transform:none;letter-spacing:0}
button:active{transform:translateY(1px)}
button:disabled{opacity:.4;cursor:default;border-color:var(--line-strong);color:var(--fg)}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(160px,1fr));gap:0 14px}
.actions{display:flex;gap:8px;flex-wrap:wrap;margin-top:18px}
.dim{color:var(--fg-3)}.small{font-size:.85em}
.banner{background:var(--bg-2);border:1px solid var(--acc);border-radius:9px;padding:14px 16px;margin:20px 0 0}
.now{display:flex;gap:14px;align-items:center;flex-wrap:wrap}
.now .big{font:var(--head-w) clamp(24px,5vw,32px)/1.08 var(--head);letter-spacing:var(--head-ls);overflow-wrap:anywhere}
.now .title{color:var(--fg-2);min-height:1.4em;overflow-wrap:anywhere;margin-top:4px}
.transport{display:flex;gap:6px;align-items:center;margin-left:auto}
.vol{display:flex;gap:12px;align-items:center;margin-top:16px}
.vol input{flex:1}
.quick{display:flex;flex-wrap:wrap;gap:7px;margin-top:16px}
.quick button{font:13px/1.2 var(--sans);letter-spacing:0;text-transform:none;background:var(--field);border-radius:9px;padding:10px 14px}
.quick button.on{border-color:var(--acc);background:color-mix(in srgb,var(--acc) 18%,var(--field));box-shadow:inset 0 0 0 1px var(--acc)}
.st{display:grid;grid-template-columns:1.8em minmax(90px,1fr) 2.2fr auto;gap:8px;align-items:center;margin:7px 0}
.st .n{text-align:right;color:var(--acc);font:12px var(--mono);font-variant-numeric:tabular-nums}
.st .b{display:flex;gap:4px}
.nets{display:flex;flex-direction:column;gap:7px;margin-top:10px;max-height:260px;overflow:auto}
.nets button{display:flex;justify-content:space-between;gap:12px;text-align:left;background:var(--field);border-radius:9px;padding:13px 14px;font:15px/1.3 var(--sans);letter-spacing:0;text-transform:none}
.nets span{color:var(--fg-3);font:11px var(--mono);letter-spacing:.04em;white-space:nowrap}
.blk{display:flex;flex-direction:column;gap:7px;margin-top:8px}
.blk>div{display:flex;gap:10px;align-items:center;justify-content:space-between;background:var(--field);border:1px solid var(--line-strong);border-radius:9px;padding:10px 12px}
.blk span{overflow-wrap:anywhere}
.blk button{padding:7px 11px;font-size:11px;flex:none}
.blk .b{display:flex;gap:6px;flex:none}
.logo{width:38px;height:38px;flex:none;border-radius:8px;background:var(--line);display:flex;align-items:center;justify-content:center;overflow:hidden}
.logo img{width:100%;height:100%;object-fit:contain;background:#fff}
#rbList>div>span:nth-child(2){flex:1;min-width:0}
.okc{color:var(--ok)}
.hint{font-size:13.5px;color:var(--fg-3);margin-top:8px;line-height:1.5}
.hint i{font-style:normal;color:var(--fg-2);font-weight:600}
table.kv{border-collapse:collapse;font-size:.92em}
table.kv td{padding:3px 18px 3px 0;vertical-align:top;overflow-wrap:anywhere}
table.kv td.dim,table.kv td:first-child{font:11px/1.6 var(--mono);letter-spacing:.06em;text-transform:uppercase;color:var(--fg-3)}
.hide{display:none!important}
#btLog{margin:10px 0 0;font:12px/1.5 var(--mono);max-height:320px;overflow:auto;white-space:pre-wrap;overflow-wrap:anywhere;background:var(--field);border:1px solid var(--line-strong);border-radius:9px;padding:12px;color:var(--fg-2);-webkit-user-select:text;user-select:text}
.lang-toggle{display:inline-flex;border:1px solid var(--line-strong);border-radius:99px;overflow:hidden}
.lang-toggle button{border:0;border-radius:0;padding:5px 12px;min-height:0;font-size:11.5px;color:var(--fg-3)}
.lang-toggle button[aria-pressed=true]{background:var(--fg);color:var(--bg)}
.lang-toggle button:hover{color:var(--acc)}
.lang-toggle button[aria-pressed=true]:hover{color:var(--bg)}
#logLink{align-self:center;font:11.5px var(--mono);letter-spacing:.04em}
/* own dialog: confirm()/alert() show nothing in the iOS "join network" window */
#dlg{position:fixed;top:0;right:0;bottom:0;left:0;z-index:10;display:flex;align-items:center;justify-content:center;padding:16px;background:rgba(5,6,10,.72)}
#dlg>div{background:var(--bg-2);border:1px solid var(--line-strong);border-radius:12px;padding:20px;width:100%;max-width:420px;max-height:100%;overflow:auto;box-shadow:0 24px 60px -20px rgba(0,0,0,.6)}
#dlgText{white-space:pre-wrap;overflow-wrap:anywhere;color:var(--fg)}
#dlg .actions{justify-content:flex-end}
/* touch screens: finger-sized targets */
@media(pointer:coarse){
 button{min-height:44px}
 button.icon{min-width:44px;padding:8px 12px;font-size:1.1em}
 input,select{min-height:44px}
 input[type=checkbox]{width:22px;height:22px;min-height:0;flex:none}
 input[type=range]{height:36px}
 .quick button{padding:10px 14px}
 .blk button{min-height:40px}
}
/* phones */
@media(max-width:600px){
 input,select{font-size:16px}  /* iOS zooms into anything smaller */
 .bar{padding:12px 16px}
 main{padding:0 16px 40px}
 section{padding:26px 0}
 .transport{margin-left:0;width:100%;justify-content:center;gap:12px}
 .transport button.icon{flex:1;max-width:90px;font-size:1.25em}
 .vol{margin-top:18px}
 .actions button{flex:1 1 auto}
 .st{grid-template-columns:1.6em 1fr auto;gap:6px;padding:10px 0;border-bottom:1px solid var(--line);margin:0}
 .st:last-child{border-bottom:0}
 .st .b{grid-row:1;grid-column:3}
 .st .u{grid-column:2/4}
 #savedList>div{flex-wrap:wrap}  /* speaker name on one line, controls below */
 #savedList>div>span:first-child{flex:1 1 100%}
 #savedList .b{flex:1 1 100%}
 #savedList .b select{flex:1;width:auto}
 table.kv{width:100%}
}
</style></head><body>
<header><div class="bar"><h1 class="brand"><span class="dot"></span>Préset</h1><div class="lang-toggle" role="group" aria-label="Language"><button type="button" data-lang="fr" aria-pressed="false">FR</button><button type="button" data-lang="en" aria-pressed="false">EN</button></div><div class="chips"><span id="chipWifi" class="chip">WiFi</span><span id="chipBt" class="chip">Bluetooth</span><span id="chipStream" class="chip">Stream</span></div></div></header>
<main>
<div id="setupBanner" class="banner hide" data-k="banner"><b>Setup mode.</b> The radio couldn't join a WiFi network (or the BOOT button was held), so it opened its own access point. Choose a network under <i>WiFi</i>; saving restarts the radio. Other settings can be changed here too and take effect after the restart.</div>

<section id="secPlayer">
 <div class="kicker">Now playing</div>
 <div class="now">
  <div style="flex:1;min-width:180px"><div class="big" id="nowLabel">—</div><div class="title" id="nowTitle"></div></div>
  <div class="transport"><button class="icon" id="btnPrev" title="Previous station">⏮</button><button class="icon" id="btnMute" title="Mute / unmute">🔇</button><button class="icon" id="btnNext" title="Next station">⏭</button></div>
 </div>
 <div class="vol"><span class="dim small">Volume</span><input type="range" id="vol" min="0" max="127"><span id="volVal" class="dim small" style="width:2.5em;text-align:right"></span></div>
 <div class="quick" id="quick"></div>
</section>

<section id="secStations">
 <h2>Stations <span class="msg" id="msgStations"></span></h2>
 <div class="hint">MP3 or AAC / HE-AAC streams over http:// or https:// (direct stream URLs or HLS .m3u8 with .aac / .mp3 segments, not .m3u / .pls playlists). The number is what the announcement plays; the speaker's ⏭ / ⏮ buttons step through the list.</div>
 <div id="stList"></div>
 <div class="actions"><button id="btnAddSt">+ Add station</button></div>
 <label>Search stations on radio-browser.info <span class="msg" id="msgSearch"></span></label>
 <div class="actions" style="margin-top:0"><input id="rbName" type="search" maxlength="64" placeholder="Station name" style="flex:1 1 180px;width:auto"><input id="rbCountry" maxlength="2" placeholder="Country (CA)" title="Two-letter country code, optional" autocapitalize="characters" style="width:9em"><button id="btnSearch">Search</button></div>
 <div class="blk" id="rbList"></div>
 <div class="grid">
  <div><label>On power-up play</label><select id="startMode"><option value="last">Last played station</option><option value="fixed">A fixed station…</option></select></div>
  <div id="startWrap"><label>Fixed station</label><select id="startStation"></select></div>
 </div>
 <div class="actions"><button class="pri" id="btnSaveSt">Save stations</button><button id="btnResetSt">Discard changes</button></div>
</section>

<section id="secInd">
 <h2>Station announcement <span class="msg" id="msgInd"></span></h2>
 <div class="hint">Played on the speaker before a station starts, so you know which number you're on.</div>
 <div class="grid">
  <div><label>Style</label><select id="indMode"></select></div>
  <div id="indWaveWrap"><label>Sound</label><select id="indWave"><option value="sine">Soft (sine)</option><option value="triangle">Mellow (triangle)</option><option value="square">Buzzy (square)</option></select></div>
 </div>
 <div class="hint" id="indDesc"></div>
 <div class="grid" id="indVoiceWrap">
  <div id="indPrefixWrap"><label class="check" style="margin:8px 0 0"><input type="checkbox" id="indPrefix"> Say “Station” first</label></div>
  <div id="indLangWrap"><label>Name language (e.g. en, de, fr)</label><input id="indLang" maxlength="10" placeholder="en"></div>
 </div>
 <div class="grid" id="indParams">
  <div id="indFreqWrap"><label>Pitch (Hz)</label><input type="number" id="indFreq" min="100" max="4000"></div>
  <div id="indToneWrap"><label id="indToneLbl">Tone length (ms)</label><input type="number" id="indTone" min="10" max="2000"></div>
  <div id="indGapWrap"><label>Gap (ms)</label><input type="number" id="indGap" min="0" max="2000"></div>
  <div><label>Pause before music (ms)</label><input type="number" id="indPause" min="0" max="5000"></div>
  <div><label>Level <span id="indLevelVal"></span></label><input type="range" id="indLevel" min="1" max="100"></div>
 </div>
 <label class="check"><input type="checkbox" id="indConn"> Also announce when the speaker connects</label>
 <div class="actions"><button class="pri" id="btnSaveInd">Save</button><button id="btnTestInd">▶ Preview on speaker</button><button id="btnPresetInd">Reset to style defaults</button></div>
</section>

<section id="secBt">
 <h2>Bluetooth speaker <span class="msg" id="msgBt"></span></h2>
 <table class="kv"><tr><td class="dim">Status</td><td id="btState">—</td></tr></table>
 <label>Saved speakers</label>
 <div class="blk" id="savedList"></div>
 <div class="hint" data-k="hintSaved"><i>Use</i> picks which saved speaker the radio plays on; the other saved speakers are turned away even if they try to connect. <i>Delete</i> removes the pairing — to use that speaker again, pair it anew.</div>
 <div class="actions"><button id="btnPair">Pair a new speaker…</button><button id="btnPairStop" class="hide">Stop scan</button><button class="danger" id="btnBlockCur">Block current speaker</button></div>
 <div id="pairBox" class="hide"><div class="dim small" id="pairState" style="margin-top:8px"></div><div class="nets" id="btNets"></div></div>
 <div class="hint" data-k="hintPair">To pair: put the speaker into pairing mode, press <i>Pair a new speaker</i> and pick it from the list. The scan runs for 90 s; meanwhile the current speaker is disconnected but stays saved — if nothing is paired, the radio goes back to it.</div>
 <label class="check" style="margin-top:14px"><input type="checkbox" id="btAuto"> Pair automatically: whenever no speaker is connected, adopt any nearby speaker that is in pairing mode</label>
 <div class="grid">
  <div><label>Minimum signal to pair (dBm)</label><input type="number" id="btRssi" min="-100" max="-30"></div>
  <div><label>Name shown on the speaker</label><input id="btName" maxlength="32"></div>
 </div>
 <div class="hint">-70 dBm ≈ same room. Lower (e.g. -85) reaches further but may pick up a neighbour's speaker.</div>
 <div class="actions"><button class="pri" id="btnSaveBt">Save</button></div>
 <h2 class="sub">Blocked speakers <span class="msg" id="msgBlk"></span></h2>
 <div class="hint">These are never paired or connected, even with automatic pairing on — e.g. a neighbour's speaker. Block by address (aa:bb:cc:dd:ee:ff) or by exact name.</div>
 <div class="blk" id="blkList"></div>
 <div class="actions"><input id="blkNew" maxlength="64" placeholder="Address or speaker name" style="flex:1 1 200px;width:auto"><button id="btnBlkAdd">Block</button></div>
 <label>Speakers in pairing mode seen recently</label>
 <div class="blk" id="seenList"></div>
 <label>Bluetooth log (since the radio started)</label>
 <div class="actions"><button id="btnLog">Show log</button><a id="logLink" class="small" href="/api/btlog" target="_blank">Open as text</a></div>
 <pre id="btLog" class="hide"></pre>
</section>

<section id="secWifi">
 <h2>WiFi <span class="msg" id="msgWifi"></span></h2>
 <div class="dim small" id="wifiNow"></div>
 <div class="actions"><button id="btnScan">Scan for networks</button></div>
 <div class="nets" id="nets"></div>
 <div class="grid">
  <div><label>Network name (SSID)</label><input id="wifiSsid" maxlength="32" autocomplete="off"></div>
  <div><label>Password</label><input id="wifiPass" type="password" maxlength="64" autocomplete="new-password"></div>
 </div>
 <div class="hint" id="wifiPassHint"></div>
 <label>Hostname</label><input id="wifiHost" maxlength="32">
 <div class="hint" data-k="hintHost">The panel is also reachable as http://<span id="hostEcho">webradio</span>.local/ (mDNS).</div>
 <div class="actions"><button class="pri" id="btnSaveWifi">Save &amp; restart</button></div>
</section>

<section id="secSys">
 <h2>System <span class="msg" id="msgSys"></span></h2>
 <table class="kv" id="sysInfo"></table>
 <label>Panel password (user “admin”; leave empty for none)</label>
 <input id="panelPass" type="password" maxlength="64" autocomplete="new-password">
 <div class="hint" id="panelPassHint">If you forget it: hold BOOT while resetting the radio to open setup mode without a password.</div>
 <div class="actions"><button class="pri" id="btnSaveSys">Save password</button><button id="btnRestart">Restart</button><button class="danger" id="btnFactory">Factory reset</button></div>
</section>
</main>
<div id="dlg" class="hide" role="dialog" aria-modal="true" aria-labelledby="dlgText"><div><div id="dlgText"></div><div class="actions"><button id="dlgNo">Cancel</button><button class="pri" id="dlgYes">OK</button></div></div></div>
<script>
const $=id=>document.getElementById(id);
/* ---------- language (FR / EN) ---------- */
let LANG='';try{LANG=localStorage.getItem('lang')||''}catch(e){}
if(LANG!=='fr'&&LANG!=='en')LANG=/^fr/i.test(navigator.language||'')?'fr':'en';
const FR={
"Now playing": "En cours de lecture",
"Previous station": "Station précédente",
"Mute / unmute": "Couper / rétablir le son",
"Next station": "Station suivante",
"Volume": "Volume",
"Stations": "Stations",
"MP3 or AAC / HE-AAC streams over http:// or https:// (direct stream URLs or HLS .m3u8 with .aac / .mp3 segments, not .m3u / .pls playlists). The number is what the announcement plays; the speaker's ⏭ / ⏮ buttons step through the list.": "Flux MP3 ou AAC / HE-AAC en http:// ou https:// (URL de flux directes ou HLS .m3u8 avec segments .aac / .mp3, pas de playlists .m3u / .pls). Le numéro est celui que l’annonce énonce ; les boutons ⏭ / ⏮ de l’enceinte parcourent la liste.",
"+ Add station": "+ Ajouter une station",
"Search stations on radio-browser.info": "Chercher des stations sur radio-browser.info",
"Station name": "Nom de la station",
"Country (CA)": "Pays (CA)",
"Two-letter country code, optional": "Code pays à deux lettres, facultatif",
"Search": "Chercher",
"On power-up play": "Au démarrage, jouer",
"Last played station": "La dernière station écoutée",
"A fixed station…": "Une station fixe…",
"Fixed station": "Station fixe",
"Save stations": "Enregistrer les stations",
"Discard changes": "Annuler les changements",
"Station announcement": "Annonce de station",
"Played on the speaker before a station starts, so you know which number you're on.": "Jouée sur l’enceinte avant le début d’une station, pour savoir sur quel numéro tu es.",
"Style": "Style",
"Sound": "Son",
"Soft (sine)": "Doux (sinus)",
"Mellow (triangle)": "Moelleux (triangle)",
"Buzzy (square)": "Bourdonnant (carré)",
"Say “Station” first": "Dire « Station » d’abord",
"Name language (e.g. en, de, fr)": "Langue du nom (ex. en, de, fr)",
"Pitch (Hz)": "Hauteur (Hz)",
"Tone length (ms)": "Durée du son (ms)",
"Gap (ms)": "Intervalle (ms)",
"Pause before music (ms)": "Pause avant la musique (ms)",
"Level": "Niveau",
"Also announce when the speaker connects": "Annoncer aussi quand l’enceinte se connecte",
"Save": "Enregistrer",
"▶ Preview on speaker": "▶ Écouter sur l’enceinte",
"Reset to style defaults": "Valeurs par défaut du style",
"Bluetooth speaker": "Enceinte Bluetooth",
"Status": "État",
"Saved speakers": "Enceintes enregistrées",
"Pair a new speaker…": "Associer une nouvelle enceinte…",
"Stop scan": "Arrêter la recherche",
"Block current speaker": "Bloquer l’enceinte actuelle",
"Pair automatically: whenever no speaker is connected, adopt any nearby speaker that is in pairing mode": "Association automatique : quand aucune enceinte n’est connectée, adopter toute enceinte proche en mode association",
"Minimum signal to pair (dBm)": "Signal minimum pour associer (dBm)",
"Name shown on the speaker": "Nom affiché sur l’enceinte",
"-70 dBm ≈ same room. Lower (e.g. -85) reaches further but may pick up a neighbour's speaker.": "-70 dBm ≈ même pièce. Plus bas (ex. -85) porte plus loin mais peut capter l’enceinte d’un voisin.",
"Blocked speakers": "Enceintes bloquées",
"These are never paired or connected, even with automatic pairing on — e.g. a neighbour's speaker. Block by address (aa:bb:cc:dd:ee:ff) or by exact name.": "Elles ne sont jamais associées ni connectées, même avec l’association automatique — par exemple l’enceinte d’un voisin. Bloque par adresse (aa:bb:cc:dd:ee:ff) ou par nom exact.",
"Address or speaker name": "Adresse ou nom de l’enceinte",
"Block": "Bloquer",
"Speakers in pairing mode seen recently": "Enceintes en mode association vues récemment",
"Bluetooth log (since the radio started)": "Journal Bluetooth (depuis le démarrage de la radio)",
"Show log": "Afficher le journal",
"Hide log": "Masquer le journal",
"Open as text": "Ouvrir en texte",
"Nothing logged yet.": "Rien d’enregistré pour l’instant.",
"WiFi": "Wi-Fi",
"Scan for networks": "Chercher des réseaux",
"Network name (SSID)": "Nom du réseau (SSID)",
"Password": "Mot de passe",
"Hostname": "Nom d’hôte",
"Save & restart": "Enregistrer et redémarrer",
"System": "Système",
"Panel password (user “admin”; leave empty for none)": "Mot de passe du panneau (utilisateur « admin » ; vide = aucun)",
"If you forget it: hold BOOT while resetting the radio to open setup mode without a password.": "Si tu l’oublies : maintiens BOOT pendant le redémarrage de la radio pour ouvrir le mode configuration sans mot de passe.",
"Save password": "Enregistrer le mot de passe",
"Restart": "Redémarrer",
"Factory reset": "Réinitialisation d’usine",
"Cancel": "Annuler",
"Saved ✓": "Enregistré ✓",
"offline": "hors ligne",
"Setup AP “{ssid}”": "Point d’accès « {ssid} »",
"Bluetooth off (setup)": "Bluetooth éteint (configuration)",
"Pairing… {n} s": "Association… {n} s",
"Searching for speaker": "Recherche de l’enceinte",
"Muted": "Muet",
"Playing": "Lecture",
"mono": "mono",
"playing": "lecture",
"waiting": "en attente",
"error": "erreur",
"connecting": "connexion",
"off": "éteint",
"Waiting for the speaker…": "En attente de l’enceinte…",
"Unmute": "Rétablir le son",
"Mute": "Couper le son",
"Bluetooth is off in setup mode": "Le Bluetooth est éteint en mode configuration",
"connected": "connecté",
"pairing window open — {n} s left": "fenêtre d’association ouverte — {n} s restantes",
"not connected, searching": "non connectée, recherche en cours",
"Saved network: {ssid}": "Réseau enregistré : {ssid}",
"none": "aucun",
"Connected to {ssid} — IP {ip} — {rssi} dBm": "Connecté à {ssid} — IP {ip} — {rssi} dBm",
"Uptime": "Fonctionne depuis",
"Internal RAM free": "RAM interne libre",
"PSRAM free": "PSRAM libre",
"{a} (lowest {b}, largest block {c})": "{a} (minimum {b}, plus grand bloc {c})",
"d": "j",
"(password set — type a new one or leave empty to remove)": "(mot de passe défini — saisis-en un nouveau ou laisse vide pour le retirer)",
"Name": "Nom",
"http://…": "http://…",
"Move up": "Monter",
"Move down": "Descendre",
"Remove": "Retirer",
"(unnamed)": "(sans nom)",
"unnamed": "sans nom",
"Station": "Station",
"radio-browser.info is unreachable — this device needs internet access": "radio-browser.info est injoignable — cet appareil doit avoir accès à internet",
"Already in your list": "Déjà dans ta liste",
"The list is full (40 stations)": "La liste est pleine (40 stations)",
"Added as #{n} — press “Save stations”": "Ajoutée en n° {n} — appuie sur « Enregistrer les stations »",
"Type a name or a country code": "Saisis un nom ou un code pays",
"Searching…": "Recherche…",
"No playable station found": "Aucune station lisible trouvée",
"HLS (may not play)": "HLS (peut ne pas fonctionner)",
"kbit/s": "kbit/s",
"Add": "Ajouter",
"Off": "Aucune",
"No announcement — the station just starts.": "Pas d’annonce — la station démarre simplement.",
"Beeps": "Bips",
"One short beep per station number (3 = beep beep beep).": "Un bip court par numéro de station (3 = bip bip bip).",
"Long & short": "Long et court",
"A long, lower beep counts 5, a short beep counts 1 (7 = long + short + short). Quick to count for bigger lists.": "Un bip long et grave vaut 5, un bip court vaut 1 (7 = long + court + court). Rapide à compter pour les longues listes.",
"Morse digits": "Chiffres en morse",
"The number in Morse code, digit by digit (12 = ·−−−− ··−−−). Tone length is the dot length.": "Le numéro en morse, chiffre par chiffre (12 = ·−−−− ··−−−). La durée du son est celle du point.",
"Chime": "Carillon",
"One bell-like “ding” per station number — gentler than beeps. Tone length is the ring time.": "Un « ding » de cloche par numéro de station — plus doux que les bips. La durée du son est le temps de résonance.",
"Rising scale": "Gamme montante",
"One note per number, climbing a major scale (do-re-mi…). The note you end on tells you where you are.": "Une note par numéro, en montant une gamme majeure (do-ré-mi…). La note finale indique où tu en es.",
"Spoken number": "Numéro parlé",
"A recorded voice says the station number (“Station twelve”).": "Une voix enregistrée dit le numéro de la station (« Station douze »).",
"Spoken name": "Nom parlé",
"An online voice (Google Translate text-to-speech) reads the station name. Needs internet access to Google; if that fails, the number is spoken instead.": "Une voix en ligne (synthèse vocale de Google Traduction) lit le nom de la station. Nécessite un accès à Google ; en cas d’échec, le numéro est annoncé à la place.",
"Dot length (ms)": "Durée du point (ms)",
"Ring time (ms)": "Durée de résonance (ms)",
"Short beep (ms) — long is 4×": "Bip court (ms) — le long dure 4×",
"Playing…": "Lecture…",
"Scan for speakers in pairing mode?\n\nThe current speaker is disconnected during the scan but stays saved. If you don't pair a new one, the radio goes back to it.": "Chercher des enceintes en mode association ?\n\nL’enceinte actuelle est déconnectée pendant la recherche mais reste enregistrée. Si tu n’en associes pas de nouvelle, la radio y retourne.",
"Scanning…": "Recherche…",
"Scan stopped": "Recherche arrêtée",
"Paired ✓": "Associée ✓",
"Could not pair — is it still in pairing mode?": "Association impossible — est-elle toujours en mode association ?",
"Scan again": "Chercher à nouveau",
"Pairing with {n}… {s} s left": "Association avec {n}… {s} s restantes",
"Scanning — click the speaker to pair. {s} s left": "Recherche — touche l’enceinte pour l’associer. {s} s restantes",
"Pairing with {n}…": "Association avec {n}…",
"pairing… · ": "association… · ",
" · saved": " · enregistrée",
" · blocked": " · bloquée",
" · open": " · ouvert",
"blocked": "bloquée",
"Searching… put the speaker into pairing mode near the radio.": "Recherche… mets l’enceinte en mode association près de la radio.",
"Volume: auto": "Volume : auto",
"Volume: speaker": "Volume : enceinte",
"Volume: radio": "Volume : radio",
"Who sets the loudness. Auto: the speaker if it supports Bluetooth volume, otherwise the radio scales the audio. Radio: always scale the audio (for speakers whose volume can't be set over Bluetooth).": "Qui règle le volume. Auto : l’enceinte si elle gère le volume Bluetooth, sinon la radio ajuste le son. Radio : la radio ajuste toujours le son (pour les enceintes dont le volume ne se règle pas en Bluetooth).",
"Volume mode saved": "Mode de volume enregistré",
" · in use, searching": " · en service, recherche",
" · connected": " · connectée",
" · volume: {v}": " · volume : {v}",
"radio": "radio",
"speaker": "enceinte",
"Use": "Utiliser",
"Delete": "Supprimer",
"Switching to {n}…": "Passage sur {n}…",
"Deleted": "Supprimée",
"Delete the pairing with {n} ({a})?": "Supprimer l’association avec {n} ({a}) ?",
"\n\nIt is the speaker in use — the radio disconnects from it.": "\n\nC’est l’enceinte en service — la radio s’en déconnecte.",
"\n\nTo use it again, pair it anew.": "\n\nPour la réutiliser, il faudra l’associer de nouveau.",
"None yet — pair a speaker.": "Aucune pour l’instant — associe une enceinte.",
"Unblock": "Débloquer",
"Unblocked": "Débloquée",
"Blocked": "Bloquée",
"None.": "Aucune.",
"Already blocked": "Déjà bloquée",
"None yet — only speakers in pairing mode show up here.": "Aucune pour l’instant — seules les enceintes en mode association apparaissent ici.",
"{n} s ago": "il y a {n} s",
"{n} min ago": "il y a {n} min",
"{n} h ago": "il y a {n} h",
"Block {n}? It is forgotten and will never be connected again (until unblocked).": "Bloquer {n} ? Elle est oubliée et ne sera plus jamais connectée (tant qu’elle n’est pas débloquée).",
"Leave the password empty to keep the saved one.": "Laisse le mot de passe vide pour garder celui qui est enregistré.",
"Leave empty for an open network.": "Laisse vide pour un réseau ouvert.",
"No networks found.": "Aucun réseau trouvé.",
"Scanning interrupts WiFi for a few seconds — the music may stutter briefly. Scan now?": "La recherche interrompt le Wi-Fi quelques secondes — la musique peut saccader un instant. Chercher maintenant ?",
"Save and restart the radio? It will join “{ssid}”. If that fails, the setup access point opens again.": "Enregistrer et redémarrer la radio ? Elle rejoindra « {ssid} ». En cas d’échec, le point d’accès de configuration s’ouvre à nouveau.",
"Saved — restarting…": "Enregistré — redémarrage…",
"Restart the radio?": "Redémarrer la radio ?",
"Restarting…": "Redémarrage…",
"Erase ALL settings (WiFi, stations, speaker, announcement) and restart in setup mode?": "Effacer TOUS les réglages (Wi-Fi, stations, enceinte, annonce) et redémarrer en mode configuration ?",
"Erased — restarting…": "Effacé — redémarrage…",
"Could not load settings: {m}": "Impossible de charger les réglages : {m}",
"Radio sent an empty or broken reply (busy?) — try again": "La radio a envoyé une réponse vide ou incomplète (occupée ?) — réessaie",
"Network name must be 1–32 characters": "Le nom du réseau doit faire 1 à 32 caractères",
"Hostname must be 1–32 characters": "Le nom d’hôte doit faire 1 à 32 caractères",
"Hostname: only letters, digits and '-'": "Nom d’hôte : uniquement des lettres, des chiffres et « - »",
"Password must be empty (open network) or 8–64 characters": "Le mot de passe doit être vide (réseau ouvert) ou faire 8 à 64 caractères",
"Device name must be 1–32 characters": "Le nom de l’appareil doit faire 1 à 32 caractères",
"Minimum signal must be between -100 and -30 dBm": "Le signal minimum doit être entre -100 et -30 dBm",
"Start station out of range": "Station de démarrage hors limites",
"Saving to flash failed": "Échec de l’écriture en mémoire flash",
"Password too long": "Mot de passe trop long",
"Not available in setup mode": "Indisponible en mode configuration",
"No speaker connected": "Aucune enceinte connectée",
"No such station": "Station inexistante",
"No stations": "Aucune station",
"Volume must be 0–127": "Le volume doit être entre 0 et 127",
"Style is Off — nothing to play": "Le style est « Aucune » — rien à jouer",
"Bad speaker address": "Adresse d’enceinte invalide",
"Not a saved speaker": "Ce n’est pas une enceinte enregistrée",
"This speaker is blocked": "Cette enceinte est bloquée",
"Volume mode must be auto, speaker or software": "Le mode de volume doit être auto, speaker ou software",
"The scan has ended — scan again": "La recherche est terminée — relance-la",
"Speaker not found by this scan": "Enceinte introuvable dans cette recherche",
"Unknown announcement mode": "Mode d’annonce inconnu",
"Unknown waveform": "Forme d’onde inconnue",
"Tone frequency must be 100–4000 Hz": "La fréquence doit être entre 100 et 4000 Hz",
"Tone length must be 10–2000 ms": "La durée du son doit être entre 10 et 2000 ms",
"Gap must be 0–2000 ms": "L’intervalle doit être entre 0 et 2000 ms",
"Pause must be 0–5000 ms": "La pause doit être entre 0 et 5000 ms",
"Level must be 1–100 %": "Le niveau doit être entre 1 et 100 %",
"Name language must be a code like en, de or en-GB": "La langue du nom doit être un code comme en, de ou en-GB",
"At least one station is required": "Au moins une station est requise",
"URL is empty": "l’URL est vide",
"URL must start with http:// or https://": "l’URL doit commencer par http:// ou https://",
"URL too long": "URL trop longue",
"name too long": "nom trop long",
"Radio is busy (low memory) - try again": "La radio est occupée (mémoire faible) — réessaie"
};
const FRH={
"banner": "<b>Mode configuration.</b> La radio n’a pas pu rejoindre un réseau Wi-Fi (ou le bouton BOOT était maintenu) : elle a ouvert son propre point d’accès. Choisis un réseau dans <i>Wi-Fi</i> ; l’enregistrement redémarre la radio. Les autres réglages peuvent aussi être modifiés ici et s’appliquent après le redémarrage.",
"hintSaved": "<i>Utiliser</i> choisit l’enceinte enregistrée sur laquelle joue la radio ; les autres sont refusées même si elles tentent de se connecter. <i>Supprimer</i> retire l’association : pour réutiliser cette enceinte, il faut l’associer de nouveau.",
"hintPair": "Pour associer : mets l’enceinte en mode association, appuie sur <i>Associer une nouvelle enceinte</i> et choisis-la dans la liste. La recherche dure 90 s ; pendant ce temps l’enceinte actuelle est déconnectée mais reste enregistrée — si rien n’est associé, la radio y retourne.",
"hintHost": "Le panneau est aussi accessible à l’adresse http://<span id=\"hostEcho\">webradio</span>.local/ (mDNS)."
};
function t(k,v){let s=(LANG==='fr'&&FR[k])||k;return v?s.replace(/\{(\w+)\}/g,(m,n)=>v[n]):s}
// Error text from the radio (always English): exact, or with a number in it.
function terr(m){
 if(LANG!=='fr'||typeof m!=='string')return m;
 if(FR[m])return FR[m];
 let x;
 if(x=/^Station (\d+): (.*)$/.exec(m))return 'Station '+x[1]+' : '+(FR[x[2]]||x[2]);
 if(x=/^At most (\d+) stations$/.exec(m))return 'Au plus '+x[1]+' stations';
 if(x=/^At most (\d+) blocked speakers$/.exec(m))return 'Au plus '+x[1]+' enceintes bloquées';
 return m;
}
const NOTR=new Set(['stList','quick','rbList','savedList','blkList','seenList','btNets','nets','sysInfo','btLog']);
function notr(n){for(let e=n.nodeType===3?n.parentElement:n;e;e=e.parentElement)if(NOTR.has(e.id)||e.tagName==='SCRIPT')return true;return false}
// Translates the page's own text; text built by the script goes through t() itself.
function applyLang(){
 document.documentElement.lang=LANG;
 for(const b of document.querySelectorAll('[data-lang]'))b.setAttribute('aria-pressed',b.dataset.lang===LANG);
 const w=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT),nodes=[];let n;while(n=w.nextNode())nodes.push(n);
 for(const x of nodes){
  if(notr(x)||x.parentElement.closest('[data-k]'))continue;
  const key=x._k||x.data.trim();if(!key||!(x._k||FR[key]))continue;
  x._k=key;const m=/^(\s*)[\s\S]*?(\s*)$/.exec(x.data);x.data=m[1]+t(key)+m[2];
 }
 for(const e of document.querySelectorAll('[data-k]')){if(e._en===undefined)e._en=e.innerHTML;e.innerHTML=LANG==='fr'?FRH[e.dataset.k]:e._en}
 for(const e of document.querySelectorAll('[title],[placeholder]')){
  if(notr(e))continue;
  for(const a of ['title','placeholder']){if(!e.hasAttribute(a))continue;e._a=e._a||{};if(e._a[a]===undefined)e._a[a]=e.getAttribute(a);e.setAttribute(a,t(e._a[a]))}
 }
 $('hostEcho').textContent=$('wifiHost').value||'webradio';
}
const MODES={
 off:{name:'Off',desc:'No announcement — the station just starts.',p:{}},
 beeps:{name:'Beeps',desc:'One short beep per station number (3 = beep beep beep).',p:{freq:500,tone:50,gap:100,pause:500,wave:'sine'}},
 longshort:{name:'Long & short',desc:'A long, lower beep counts 5, a short beep counts 1 (7 = long + short + short). Quick to count for bigger lists.',p:{freq:600,tone:60,gap:120,pause:500,wave:'sine'}},
 morse:{name:'Morse digits',desc:'The number in Morse code, digit by digit (12 = ·−−−− ··−−−). Tone length is the dot length.',p:{freq:700,tone:70,gap:0,pause:600,wave:'sine'}},
 chime:{name:'Chime',desc:'One bell-like “ding” per station number — gentler than beeps. Tone length is the ring time.',p:{freq:880,tone:350,gap:40,pause:400,wave:'sine'}},
 scale:{name:'Rising scale',desc:'One note per number, climbing a major scale (do-re-mi…). The note you end on tells you where you are.',p:{freq:440,tone:130,gap:30,pause:500,wave:'triangle'}},
 voice:{name:'Spoken number',desc:'A recorded voice says the station number (“Station twelve”).',p:{pause:300}},
 name:{name:'Spoken name',desc:'An online voice (Google Translate text-to-speech) reads the station name. Needs internet access to Google; if that fails, the number is spoken instead.',p:{pause:300}}
};
let cfg=null,st=null,stations=[],scanTimer=null,volBusy=false;

async function api(path,body){
 const o=body===undefined?{}:{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)};
 const r=await fetch(path,o);let j=null;try{j=await r.json()}catch(e){}
 if(!r.ok)throw new Error(terr((j&&j.error)||('HTTP '+r.status)));
 if(!j||typeof j!=='object')throw new Error(t('Radio sent an empty or broken reply (busy?) — try again'));return j;
}
function flash(id,text,bad){const e=$(id);e.textContent=t(text);e.style.color=bad?'var(--bad)':'var(--ok)';clearTimeout(e._t);e._t=setTimeout(()=>{e.textContent=''},bad?8000:3500)}
let dlgDone=null;
function dialog(text,isConfirm){
 if(dlgDone)dlgDone(false);
 $('dlgText').textContent=t(text);
 $('dlgNo').classList.toggle('hide',!isConfirm);
 $('dlg').classList.remove('hide');
 $('dlgYes').focus();
 return new Promise(res=>{dlgDone=ok=>{dlgDone=null;$('dlg').classList.add('hide');res(ok)}});
}
const ask=text=>dialog(text,true),tell=text=>dialog(text,false);
$('dlgYes').onclick=()=>dlgDone&&dlgDone(true);
$('dlgNo').onclick=()=>dlgDone&&dlgDone(false);
document.addEventListener('keydown',e=>{if(e.key==='Escape'&&dlgDone)dlgDone(false)});
async function run(msg,fn,okText){try{await fn();if(msg)flash(msg,okText||'Saved ✓')}catch(e){if(msg)flash(msg,e.message,true);else tell(e.message)}}
function el(tag,props,...kids){const e=document.createElement(tag);Object.assign(e,props||{});for(const k of kids)e.append(k);return e}
function chip(id,text,cls){const c=$(id);c.textContent=text;c.className='chip '+(cls||'')}
const setupMode=()=>st&&st.mode==='setup';

/* ---------- status ---------- */
async function poll(){
 // A busy radio can send an empty or partial status: skip that poll, keep the last good one.
 let n;try{n=await api('/api/status')}catch(e){chip('chipWifi',t('offline'),'bad');return}
 if(!n.wifi||!n.bt||!n.stream||!n.heap)return;
 st=n;
 const w=st.wifi,b=st.bt,s=st.stream;
 $('setupBanner').classList.toggle('hide',!setupMode());
 $('secPlayer').classList.toggle('hide',setupMode());
 $('secWifi').style.order=setupMode()?-1:0;
 chip('chipWifi',setupMode()?t('Setup AP “{ssid}”',{ssid:w.apSsid}):t('WiFi')+' '+w.ssid+' · '+w.rssi+' dBm',setupMode()?'warn':(w.rssi>-75?'ok':'warn'));
 if(!b.running)chip('chipBt',t('Bluetooth off (setup)'),'');
 else if(b.connected)chip('chipBt','🔊 '+(b.speaker||b.address),'ok');
 else chip('chipBt',b.pairing>0?t('Pairing… {n} s',{n:b.pairing}):t('Searching for speaker'),'warn');
 chip('chipStream',s.state==='playing'?(s.muted?t('Muted'):t('Playing'))+(s.codec?' · '+s.codec+(s.rate?' '+(s.rate/1000)+' kHz'+(s.channels===1?' '+t('mono'):''):''):''):t(s.state),s.state==='playing'?'ok':(s.state==='error'?'bad':''));
 if(!setupMode()){
  $('nowLabel').textContent=s.label?('#'+(s.index+1)+'  '+s.label):'—';
  $('nowTitle').textContent=s.state==='playing'?(s.title||''):(b.connected?t(s.state):t('Waiting for the speaker…'));
  if(!volBusy){$('vol').value=s.volume;$('volVal').textContent=s.volume}
  $('btnMute').textContent=s.muted?'🔇':'🔈';
  $('btnMute').title=s.muted?t('Unmute'):t('Mute');
  for(const x of $('quick').children)x.classList.toggle('on',+x.dataset.i===s.index);
  for(const id of ['btnPrev','btnNext','btnMute','vol','btnTestInd'])$(id).disabled=!b.connected;
 } else $('btnTestInd').disabled=true;
 $('btState').textContent=!b.running?t('Bluetooth is off in setup mode'):b.connected?t('connected'):b.pairing>0?t('pairing window open — {n} s left',{n:b.pairing}):t('not connected, searching');
 $('btnPair').disabled=!b.running;
 renderSaved(b);
 $('btnBlockCur').disabled=!b.running||!b.address;
 renderSeen(b.seen||[]);
 renderScan(b);
 $('wifiNow').textContent=setupMode()?t('Saved network: {ssid}',{ssid:cfg&&cfg.wifi.ssid||t('none')}):t('Connected to {ssid} — IP {ip} — {rssi} dBm',{ssid:w.ssid,ip:w.ip,rssi:w.rssi});
 const h=st.heap,kb=v=>(v/1024).toFixed(0)+' KB';
 $('sysInfo').replaceChildren(...[[t('Uptime'),fmtUp(st.uptime)],[t('Internal RAM free'),t('{a} (lowest {b}, largest block {c})',{a:kb(h.internalFree),b:kb(h.internalMin),c:kb(h.largestBlock)})],[t('PSRAM free'),kb(h.psramFree)]].map(([k,v])=>el('tr',{},el('td',{className:'dim',textContent:k}),el('td',{textContent:v}))));
}
function fmtUp(s){const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return(d?d+t('d')+' ':'')+h+'h '+m+'m'}

/* ---------- config ---------- */
async function loadConfig(){
 cfg=await api('/api/config');
 stations=cfg.stations.list.map(x=>({...x}));renderStations();renderQuick();
 $('startMode').value=cfg.stations.resumeLast?'last':'fixed';$('startStation').value=cfg.stations.startStation;startModeChanged();
 fillInd(cfg.indicator);
 renderBlocked();
 $('btAuto').checked=cfg.bt.autoPair;$('btRssi').value=cfg.bt.minRssi;$('btName').value=cfg.bt.localName;
 $('wifiSsid').value=cfg.wifi.ssid;$('wifiPass').value='';$('wifiHost').value=cfg.wifi.hostname;$('hostEcho').textContent=cfg.wifi.hostname;wifiPassHint();
 $('panelPass').value='';setPassPh();
}

function setPassPh(){$('panelPass').placeholder=cfg&&cfg.system.hasPanelPass?t('(password set — type a new one or leave empty to remove)'):''}

/* ---------- player ---------- */
function renderQuick(){
 $('quick').replaceChildren(...cfg.stations.list.map((s,i)=>{const b=el('button',{textContent:(i+1)+' · '+s.label});b.dataset.i=i;b.onclick=()=>run(null,()=>api('/api/play',{index:i}).then(poll));return b}));
}
$('btnPrev').onclick=()=>run(null,()=>api('/api/play',{delta:-1}).then(poll));
$('btnNext').onclick=()=>run(null,()=>api('/api/play',{delta:1}).then(poll));
$('btnMute').onclick=()=>run(null,()=>api('/api/mute',{muted:!st.stream.muted}).then(poll));
$('vol').oninput=()=>{volBusy=true;$('volVal').textContent=$('vol').value};
$('vol').onchange=()=>run(null,()=>api('/api/volume',{volume:+$('vol').value}).finally(()=>{volBusy=false;poll()}));

/* ---------- stations ---------- */
function collectStations(){stations=[...$('stList').children].map(r=>({label:r.querySelector('.l').value,url:r.querySelector('.u').value}))}
function renderStations(){
 $('stList').replaceChildren(...stations.map((s,i)=>{
  const mv=(d)=>()=>{collectStations();const j=i+d;if(j<0||j>=stations.length)return;[stations[i],stations[j]]=[stations[j],stations[i]];renderStations()};
  const del=()=>{collectStations();stations.splice(i,1);renderStations()};
  return el('div',{className:'st'},el('span',{className:'n',textContent:i+1}),
   el('input',{className:'l',value:s.label,placeholder:t('Name'),maxLength:48}),
   el('input',{className:'u',value:s.url,placeholder:'http://…',maxLength:256}),
   el('span',{className:'b'},el('button',{className:'icon',textContent:'↑',title:t('Move up'),disabled:i==0,onclick:mv(-1)}),el('button',{className:'icon',textContent:'↓',title:t('Move down'),disabled:i==stations.length-1,onclick:mv(1)}),el('button',{className:'icon danger',textContent:'✕',title:t('Remove'),onclick:del})));
 }));
 const sel=$('startStation'),cur=sel.value;
 sel.replaceChildren(...stations.map((s,i)=>el('option',{value:i,textContent:(i+1)+' · '+(s.label||t('(unnamed)'))})));
 sel.value=cur<stations.length?cur:0;
}
function startModeChanged(){$('startWrap').classList.toggle('hide',$('startMode').value!=='fixed')}
$('startMode').onchange=startModeChanged;
$('btnAddSt').onclick=()=>{collectStations();stations.push({label:'',url:''});renderStations();$('stList').lastChild.querySelector('.l').focus()};
/* ---------- station search (radio-browser.info, queried by the browser) ---------- */
const RB_HOSTS=['all.api.radio-browser.info','de1.api.radio-browser.info'];
let rbSeq=0;
async function rbFetch(query){
 for(const h of RB_HOSTS){
  try{const r=await fetch('https://'+h+'/json/stations/search?'+query,{signal:AbortSignal.timeout?AbortSignal.timeout(10000):undefined});if(r.ok)return await r.json()}catch(e){}
 }
 throw new Error(t('radio-browser.info is unreachable — this device needs internet access'));
}
// The radio stores names as at most 48 bytes of UTF-8.
function clipName(s){let out='',n=0;for(const c of s.trim()){n+=new TextEncoder().encode(c).length;if(n>48)break;out+=c}return out}
// What the radio can play: direct MP3 / AAC streams and HLS, no .m3u / .pls.
function rbPlayable(x){const u=x.url_resolved||'';return /^https?:\/\//i.test(u)&&u.length<=256&&/^(MP3|AAC|AAC\+)$/i.test(x.codec)&&!/\.(m3u|pls)(\?|$)/i.test(u)}
// The station's picture, or a radio symbol if it has none or it won't load.
function rbLogo(url){
 const box=el('span',{className:'logo',textContent:'📻'});
 if(/^https?:\/\//i.test(url||'')){
  const img=el('img',{alt:'',referrerPolicy:'no-referrer'});
  img.onload=()=>box.replaceChildren(img);
  img.src=url;
 }
 return box;
}
function rbAdd(x){
 collectStations();
 if(stations.some(s=>s.url===x.url_resolved))return flash('msgSearch','Already in your list',true);
 stations=stations.filter(s=>s.label.trim()||s.url.trim());
 if(stations.length>=40)return flash('msgSearch','The list is full (40 stations)',true);
 stations.push({label:clipName(x.name)||t('Station'),url:x.url_resolved});renderStations();
 flash('msgSearch',t('Added as #{n} — press “Save stations”',{n:stations.length}));
}
async function rbSearch(){
 const name=$('rbName').value.trim(),cc=$('rbCountry').value.trim().toUpperCase(),seq=++rbSeq;
 if(!name&&!cc)return flash('msgSearch','Type a name or a country code',true);
 const note=t=>$('rbList').replaceChildren(el('div',{className:'dim small',textContent:t}));
 note(t('Searching…'));
 const q=new URLSearchParams({name,hidebroken:'true',order:'clickcount',reverse:'true',limit:'60'});
 if(cc)q.set('countrycode',cc);
 let found;try{found=await rbFetch(q)}catch(e){if(seq===rbSeq)note(e.message);return}
 if(seq!==rbSeq)return;
 const seen=new Set(),list=found.filter(x=>rbPlayable(x)&&!seen.has(x.url_resolved)&&seen.add(x.url_resolved)).slice(0,20);
 if(!list.length)return note(t('No playable station found'));
 $('rbList').replaceChildren(...list.map(x=>{
  const info=[x.countrycode,x.codec,x.bitrate?x.bitrate+' '+t('kbit/s'):'',x.hls?t('HLS (may not play)'):''].filter(Boolean).join(' · ');
  return el('div',{},rbLogo(x.favicon),el('span',{},el('div',{textContent:x.name,style:'border:0;padding:0'}),el('span',{className:'dim small',textContent:info})),el('button',{textContent:t('Add'),onclick:()=>rbAdd(x)}));
 }));
}
$('btnSearch').onclick=rbSearch;
for(const id of ['rbName','rbCountry'])$(id).onkeydown=e=>{if(e.key==='Enter')rbSearch()};
$('btnResetSt').onclick=()=>{stations=cfg.stations.list.map(x=>({...x}));renderStations()};
$('btnSaveSt').onclick=()=>run('msgStations',async()=>{collectStations();
 await api('/api/stations',{list:stations,resumeLast:$('startMode').value==='last',startStation:+$('startStation').value});
 await loadConfig();poll()});

/* ---------- announcement ---------- */
function fillModes(){const v=$('indMode').value;$('indMode').replaceChildren(...Object.entries(MODES).map(([k,m])=>el('option',{value:k,textContent:t(m.name)})));if(v)$('indMode').value=v}
fillModes();
function fillInd(c){$('indMode').value=c.mode;$('indLang').value=c.nameLang||'en';$('indPrefix').checked=c.sayPrefix!==false;$('indWave').value=c.wave;$('indFreq').value=c.freq;$('indTone').value=c.tone;$('indGap').value=c.gap;$('indPause').value=c.pause;$('indLevel').value=c.level;$('indConn').checked=c.onConnect;indModeUi()}
function readInd(){return{mode:$('indMode').value,wave:$('indWave').value,freq:+$('indFreq').value,tone:+$('indTone').value,gap:+$('indGap').value,pause:+$('indPause').value,level:+$('indLevel').value,onConnect:$('indConn').checked,nameLang:$('indLang').value.trim()||'en',sayPrefix:$('indPrefix').checked}}
function indModeUi(){const m=$('indMode').value;$('indDesc').textContent=t(MODES[m].desc);
 const v=m==='voice'||m==='name';
 $('indParams').classList.toggle('hide',m==='off');$('indWave').disabled=m==='off';
 $('indVoiceWrap').classList.toggle('hide',!v);
 $('indPrefixWrap').classList.toggle('hide',m!=='voice');$('indLangWrap').classList.toggle('hide',m!=='name');
 for(const id of ['indWaveWrap','indFreqWrap','indToneWrap'])$(id).classList.toggle('hide',v);
 $('indGapWrap').classList.toggle('hide',m==='morse'||v);
 $('indToneLbl').textContent=t(m==='morse'?'Dot length (ms)':m==='chime'?'Ring time (ms)':m==='longshort'?'Short beep (ms) — long is 4×':'Tone length (ms)');
 $('indLevelVal').textContent=$('indLevel').value+' %'}
function applyPreset(){const p=MODES[$('indMode').value].p;for(const k of ['freq','tone','gap','pause'])if(p[k]!=null)$('ind'+k[0].toUpperCase()+k.slice(1)).value=p[k];if(p.wave)$('indWave').value=p.wave;indModeUi()}
$('indMode').onchange=applyPreset;$('btnPresetInd').onclick=applyPreset;$('indLevel').oninput=indModeUi;
$('btnSaveInd').onclick=()=>run('msgInd',async()=>{await api('/api/indicator',readInd());cfg.indicator=readInd()});
$('btnTestInd').onclick=()=>run('msgInd',()=>api('/api/indicator/test',readInd()),'Playing…');

/* ---------- bluetooth ---------- */
$('btnSaveBt').onclick=()=>run('msgBt',()=>api('/api/bt',{autoPair:$('btAuto').checked,minRssi:+$('btRssi').value,localName:$('btName').value}));
$('btnPair').onclick=async()=>{if((st&&st.bt.pairing>0)||await ask('Scan for speakers in pairing mode?\n\nThe current speaker is disconnected during the scan but stays saved. If you don\'t pair a new one, the radio goes back to it.'))run('msgBt',()=>api('/api/bt/pair',{}).then(poll),'Scanning…')};
$('btnPairStop').onclick=()=>run('msgBt',()=>api('/api/bt/pair/cancel',{}).then(poll),'Scan stopped');
let pairTarget='';
function renderScan(b){
 const on=b.running&&b.pairing>0,list=(b.scan||[]).slice().sort((x,y)=>y.rssi-x.rssi);
 if(pairTarget&&!b.pairingWith){flash('msgBt',b.connected&&b.address===pairTarget?'Paired ✓':'Could not pair — is it still in pairing mode?',!(b.connected&&b.address===pairTarget))}
 pairTarget=b.pairingWith||'';
 $('pairBox').classList.toggle('hide',!on);
 $('btnPairStop').classList.toggle('hide',!on);
 $('btnPair').textContent=t(on?'Scan again':'Pair a new speaker…');
 if(!on)return;
 $('pairState').textContent=pairTarget?t('Pairing with {n}… {s} s left',{n:pairTarget,s:b.pairing}):t('Scanning — click the speaker to pair. {s} s left',{s:b.pairing});
 $('btNets').replaceChildren(...(list.length?list.map(x=>el('button',{disabled:x.blocked||!!pairTarget,
  onclick:()=>run('msgBt',()=>api('/api/bt/pair/with',{address:x.address}).then(poll),t('Pairing with {n}…',{n:x.name||x.address}))},
  (x.name||t('unnamed'))+' ('+x.address+')',
  el('span',{textContent:(x.address===pairTarget?t('pairing… · '):'')+x.rssi+' dBm'+(x.saved?t(' · saved'):'')+(x.blocked?t(' · blocked'):'')}))):
  [el('span',{className:'dim small',textContent:t('Searching… put the speaker into pairing mode near the radio.')})]));
}
const VOL_MODES={auto:'Volume: auto',speaker:'Volume: speaker',software:'Volume: radio'};
function volModeSelect(x,b){
 const s=el('select',{title:t('Who sets the loudness. Auto: the speaker if it supports Bluetooth volume, otherwise the radio scales the audio. Radio: always scale the audio (for speakers whose volume can\'t be set over Bluetooth).'),disabled:!b.running},
  ...Object.entries(VOL_MODES).map(([v,tx])=>el('option',{value:v,textContent:t(tx),selected:x.volMode===v})));
 s.onchange=()=>run('msgBt',()=>api('/api/bt/volmode',{address:x.address,mode:s.value}).then(poll),'Volume mode saved');
 return s;
}
function renderSaved(b){
 const f=document.activeElement;if(f&&f.tagName==='SELECT'&&$('savedList').contains(f))return; // don't close an open dropdown
 const l=b.saved||[],nm=x=>x.name||t('unnamed');
 $('savedList').replaceChildren(...(l.length?l.map(x=>el('div',{},
  el('span',{},nm(x)+' ('+x.address+')',x.active?el('b',{className:'okc',textContent:t(b.connected?' · connected':' · in use, searching')}):'',
   x.active&&b.connected&&b.volumeControl?el('span',{className:'dim small',textContent:t(' · volume: {v}',{v:t(b.volumeControl==='software'?'radio':'speaker')})}):''),
  el('span',{className:'b'},
   volModeSelect(x,b),
   el('button',{textContent:t('Use'),disabled:x.active||!b.running,onclick:()=>run('msgBt',()=>api('/api/bt/use',{address:x.address}).then(poll),t('Switching to {n}…',{n:nm(x)}))}),
   el('button',{className:'danger',textContent:t('Delete'),disabled:!b.running,onclick:async()=>{if(await ask(t('Delete the pairing with {n} ({a})?',{n:nm(x),a:x.address})+(x.active?t('\n\nIt is the speaker in use — the radio disconnects from it.'):'')+t('\n\nTo use it again, pair it anew.')))run('msgBt',()=>api('/api/bt/delete',{address:x.address}).then(poll),'Deleted')}})))
 ):[el('span',{className:'dim small',textContent:t('None yet — pair a speaker.')})]));
}
function renderBlocked(){
 const l=cfg.bt.blocked||[];
 $('blkList').replaceChildren(...(l.length?l.map(e=>el('div',{},el('span',{textContent:e}),el('button',{textContent:t('Unblock'),onclick:()=>saveBlocked(l.filter(x=>x!==e),'Unblocked')}))):[el('span',{className:'dim small',textContent:t('None.')})]));
}
function renderSeen(list){
 $('seenList').replaceChildren(...(list.length?list.map(x=>el('div',{},el('span',{textContent:(x.name||t('unnamed'))+' ('+x.address+') · '+x.rssi+' dBm · '+fmtAgo(x.ago)}),x.blocked?el('span',{className:'dim small',textContent:t('blocked')}):el('button',{className:'danger',textContent:t('Block'),onclick:()=>blockEntry(x.address)}))):[el('span',{className:'dim small',textContent:t('None yet — only speakers in pairing mode show up here.')})]));
}
function fmtAgo(s){return s<60?t('{n} s ago',{n:s}):s<3600?t('{n} min ago',{n:Math.floor(s/60)}):t('{n} h ago',{n:Math.floor(s/3600)})}
async function saveBlocked(list,okText){
 await run('msgBlk',async()=>{await api('/api/bt/blocked',{blocked:list});cfg.bt.blocked=(await api('/api/config')).bt.blocked;renderBlocked();await poll()},okText);
}
function blockEntry(e){
 e=e.trim();if(!e)return;
 const l=cfg.bt.blocked||[];
 if(l.some(x=>x.toLowerCase()===e.toLowerCase()))return flash('msgBlk','Already blocked',true);
 saveBlocked([...l,e],'Blocked');
}
$('btnBlkAdd').onclick=()=>{blockEntry($('blkNew').value);$('blkNew').value=''};
$('blkNew').onkeydown=e=>{if(e.key==='Enter')$('btnBlkAdd').click()};
$('btnBlockCur').onclick=async()=>{const b=st.bt;if(b.address&&await ask(t('Block {n}? It is forgotten and will never be connected again (until unblocked).',{n:b.speaker||b.address})))blockEntry(b.address)};

async function loadLog(){
 const p=$('btLog');if(p.classList.contains('hide'))return;
 try{const r=await fetch('/api/btlog');if(!r.ok)return;const txt=await r.text()||t('Nothing logged yet.');
  if(txt!==p.textContent&&String(getSelection())===''){const end=p.scrollTop+p.clientHeight>=p.scrollHeight-20;p.textContent=txt;if(end)p.scrollTop=p.scrollHeight}
 }catch(e){}
}
$('btnLog').onclick=()=>{const hidden=$('btLog').classList.toggle('hide');$('btnLog').textContent=t(hidden?'Show log':'Hide log');loadLog()};
setInterval(loadLog,3000);

/* ---------- wifi ---------- */
function wifiPassHint(){const same=cfg&&$('wifiSsid').value===cfg.wifi.ssid&&cfg.wifi.hasPass;$('wifiPassHint').textContent=t(same?'Leave the password empty to keep the saved one.':'Leave empty for an open network.');}
$('wifiSsid').oninput=wifiPassHint;
$('wifiHost').oninput=()=>$('hostEcho').textContent=$('wifiHost').value||'webradio';
async function scan(start){
 clearTimeout(scanTimer);
 try{const r=await api('/api/wifi/scan'+(start?'?start=1':''));
  if(r.running){$('nets').replaceChildren(el('span',{className:'dim small',textContent:t('Scanning…')}));scanTimer=setTimeout(()=>scan(false),1200);return}
  $('nets').replaceChildren(...(r.networks.length?r.networks.map(n=>el('button',{onclick:()=>{$('wifiSsid').value=n.ssid;wifiPassHint();$('wifiPass').focus()}},n.ssid,el('span',{textContent:n.rssi+' dBm'+(n.open?t(' · open'):'')}))):[el('span',{className:'dim small',textContent:t('No networks found.')})]));
 }catch(e){flash('msgWifi',e.message,true)}
}
$('btnScan').onclick=async()=>{if(!setupMode()&&!await ask('Scanning interrupts WiFi for a few seconds — the music may stutter briefly. Scan now?'))return;scan(true)};
$('btnSaveWifi').onclick=async()=>{
 const body={ssid:$('wifiSsid').value.trim(),hostname:$('wifiHost').value.trim()};
 const same=cfg&&body.ssid===cfg.wifi.ssid&&cfg.wifi.hasPass;
 if($('wifiPass').value||!same)body.pass=$('wifiPass').value;
 if(!await ask(t('Save and restart the radio? It will join “{ssid}”. If that fails, the setup access point opens again.',{ssid:body.ssid})))return;
 run('msgWifi',()=>api('/api/wifi',body),'Saved — restarting…');
};

/* ---------- system ---------- */
$('btnSaveSys').onclick=()=>run('msgSys',async()=>{await api('/api/system',{panelPass:$('panelPass').value});await loadConfig()});
$('btnRestart').onclick=async()=>{if(await ask('Restart the radio?'))run('msgSys',()=>api('/api/restart',{}),'Restarting…')};
$('btnFactory').onclick=async()=>{if(await ask('Erase ALL settings (WiFi, stations, speaker, announcement) and restart in setup mode?'))run('msgSys',()=>api('/api/factory-reset',{}),'Erased — restarting…')};

function refreshLang(){
 applyLang();fillModes();indModeUi();wifiPassHint();setPassPh();
 if(cfg){collectStations();renderStations();renderBlocked()}
 $('btnLog').textContent=t($('btLog').classList.contains('hide')?'Show log':'Hide log');
 if(st)poll();
}
for(const b of document.querySelectorAll('[data-lang]'))b.onclick=()=>{LANG=b.dataset.lang;try{localStorage.setItem('lang',LANG)}catch(e){}refreshLang()};
refreshLang();
(async()=>{try{await loadConfig()}catch(e){await tell(t('Could not load settings: {m}',{m:e.message}))}await poll();if(setupMode())scan(true);setInterval(poll,2000)})();
</script></body></html>
)HTML";
