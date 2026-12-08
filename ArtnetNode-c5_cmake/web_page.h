/*
 * web_page.h
 *
 *  Created on: Dec 5, 2026
 *      Author: dkroeske
 */

#ifndef WEB_PAGE_H
#define WEB_PAGE_H

const char INDEX_HTML[] =
"<!DOCTYPE html><html lang='en'><head><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>STM32 Art-Net Node</title>"
"<style>"
":root{--bg:#0f172a;--card:#1e293b;--border:#334155;--text:#f8fafc;--muted:#94a3b8;--accent:#3b82f6;--accent-hover:#2563eb;--ok:#10b981;--err:#ef4444}"
"*{box-sizing:border-box;margin:0;padding:0}"
"body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;background:var(--bg);color:var(--text);padding:24px 16px;line-height:1.5}"
".wrap{max-width:680px;margin:0 auto}"
".header{display:flex;justify-content:space-between;align-items:center;margin-bottom:20px}"
".header h1{font-size:20px;font-weight:700;letter-spacing:-0.3px}"
".badge{display:inline-flex;align-items:center;gap:6px;background:rgba(16,185,129,0.15);color:var(--ok);border:1px solid rgba(16,185,129,0.3);padding:4px 12px;border-radius:99px;font-size:12px;font-weight:600;transition:all .2s}"
".dot{width:8px;height:8px;background:var(--ok);border-radius:50%;box-shadow:0 0 8px var(--ok);transition:all .2s}"
".badge.off{background:rgba(239,68,68,0.15);color:var(--err);border-color:rgba(239,68,68,0.3)}"
".badge.off .dot{background:var(--err);box-shadow:0 0 8px var(--err)}"
".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:12px;margin-bottom:20px}"
".stat{background:var(--card);border:1px solid var(--border);border-radius:12px;padding:16px}"
".stat-lbl{font-size:11px;text-transform:uppercase;letter-spacing:0.6px;color:var(--muted);margin-bottom:4px;font-weight:600}"
".stat-val{font-size:22px;font-weight:700;color:var(--text)}"
".stat-sub{font-size:12px;color:var(--muted);margin-top:2px}"
".card{background:var(--card);border:1px solid var(--border);border-radius:12px;padding:20px;box-shadow:0 4px 20px rgba(0,0,0,0.2)}"
".card h2{font-size:16px;font-weight:600;margin-bottom:16px;padding-bottom:12px;border-bottom:1px solid var(--border)}"
".field{margin-bottom:16px}"
"label{display:block;font-size:13px;font-weight:500;color:var(--muted);margin-bottom:6px}"
"input,select{width:100%;background:var(--bg);color:var(--text);border:1px solid var(--border);border-radius:8px;padding:10px 12px;font-size:14px;outline:none;transition:border-color .2s}"
"input:focus,select:focus{border-color:var(--accent)}"
".row{display:grid;grid-template-columns:1fr 1fr;gap:12px}"
"button{width:100%;background:var(--accent);color:#fff;border:none;border-radius:8px;padding:12px;font-size:14px;font-weight:600;cursor:pointer;transition:background .2s;margin-top:4px}"
"button:hover{background:var(--accent-hover)}"
"@media(max-width:480px){.row{grid-template-columns:1fr}}"
"</style></head><body>"

"<div class='wrap'>"
"<div class='header'><h1>STM32 Art-Net Node</h1><span class='badge off' id='badge'><span class='dot'></span><span id='st'>OFFLINE</span></span></div>"

"<div class='grid'>"
"<div class='stat'><div class='stat-lbl'>Frame Rate</div><div class='stat-val' id='fps'>0 FPS</div><div class='stat-sub'>Live output</div></div>"
"<div class='stat'><div class='stat-lbl'>DMX Packets</div><div class='stat-val' id='pkt'>0</div><div class='stat-sub'>received</div></div>"
"<div class='stat'><div class='stat-lbl'>Universes</div><div class='stat-val' id='uni'>0</div><div class='stat-sub' id='ord'>GRB</div></div>"
"<div class='stat'><div class='stat-lbl'>Active LEDs</div><div class='stat-val' id='leds'>0</div><div class='stat-sub'>Max 340 px</div></div>"
"</div>"

"<div class='card'><h2>Node Configuration</h2>"
"<form method='POST' action='/save'>"
"<div class='row'>"
"<div class='field'><label for='in_leds'>Number of LEDs (1-340)</label><input type='number' name='leds' id='in_leds' min='1' max='340' required></div>"
"<div class='field'><label for='in_uni'>Start Universe (0-32767)</label><input type='number' name='uni' id='in_uni' min='0' max='32767' required></div>"
"</div>"
"<div class='field'><label for='in_order'>Pixel Color Order</label>"
"<select name='order' id='in_order'>"
"<option value='0'>GRB (WS2812B)</option>"
"<option value='1'>RGB (WS2811)</option>"
"</select></div>"
"<button type='submit'>Save &amp; Reboot</button>"
"</form></div>"
"</div>"

"<script>"
"let init=false;"
"function upd(){"
"fetch('/status.json').then(r=>r.json()).then(d=>{"
"const b=document.getElementById('badge'),s=document.getElementById('st');"
"if(d.online){b.classList.remove('off');s.innerText='ONLINE';}"
"else{b.classList.add('off');s.innerText='OFFLINE';}"
"document.getElementById('fps').innerText=d.fps+' FPS';"
"document.getElementById('pkt').innerText=d.pkt;"
"document.getElementById('uni').innerText=d.uni_str;"
"document.getElementById('leds').innerText=d.leds;"
"document.getElementById('ord').innerText=(d.order==0?'GRB Mode':'RGB Mode');"
"if(!init){"
"document.getElementById('in_leds').value=d.leds;"
"document.getElementById('in_uni').value=d.uni;"
"document.getElementById('in_order').value=d.order;"
"init=true;}"
"});}"
"setInterval(upd,1000);setTimeout(upd,300);"
"</script></body></html>";

#endif /* WEB_PAGE_H_ */



