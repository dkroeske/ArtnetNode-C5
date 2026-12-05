/*
 * web_page.h
 *
 *  Created on: Dec 5, 2026
 *      Author: dkroeske
 */

#ifndef WEB_PAGE_H
#define WEB_PAGE_H

const char INDEX_HTML[] =
"<!DOCTYPE html><html><head><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>STM32 Art-Net Node</title>"
"<style>"
"body{font-family:Arial,sans-serif;background:#1a1a1a;color:#eee;margin:0;padding:15px}"
".box{background:#2b2b2b;border:1px solid #444;border-radius:4px;max-width:650px;margin:0 auto 15px;padding:15px}"
"h2{margin:0 0 10px;background:#005a9e;padding:8px 12px;font-size:16px;border-radius:3px}"
"table{width:100%;border-collapse:collapse;font-size:14px}"
"td,th{padding:8px;border-bottom:1px solid #3a3a3a;text-align:left}"
".ok{background:#2e7d32;color:#fff;padding:3px 8px;border-radius:3px;font-weight:bold}"
"input,select{background:#1a1a1a;color:#fff;border:1px solid #555;padding:6px;width:100%;box-sizing:border-box}"
"button{background:#005a9e;color:#fff;border:none;padding:10px 15px;cursor:pointer;font-weight:bold;width:100%;margin-top:10px}"
"button:hover{background:#0073cc}"
"</style></head><body>"

"<div class='box'><h2>System & Art-Net Status</h2>"
"<table>"
"<tr><th>Status</th><td><span class='ok' id='st'>ONLINE</span></td><th>IP Address</th><td id='ip'>-</td></tr>"
"<tr><th>Art-Net Packets</th><td id='pkt'>0</td><th>Active Universe</th><td id='uni'>0</td></tr>"
"<tr><th>LED Count</th><td id='leds'>0</td><th>Frame Rate</th><td id='fps'>0 FPS</td></tr>"
"</table></div>"

"<div class='box'><h2>Node Configuration</h2>"
"<form method='POST' action='/save'>"
"<table>"
"<tr><td>Number of LEDs (1-512)</td><td><input type='number' name='leds' id='in_leds' min='1' max='512'></td></tr>"
"<tr><td>Art-Net Universe</td><td><input type='number' name='uni' id='in_uni' min='0' max='15'></td></tr>"
"<tr><td>Color Order</td><td><select name='order' id='in_order'><option value='0'>GRB (WS2812B)</option><option value='1'>RGB</option></select></td></tr>"
"</table>"
"<button type='submit'>Apply Changes</button>"
"</form></div>"

"<script>"
"let init=false;"
"function upd(){"
"fetch('/status.json').then(r=>r.json()).then(d=>{"
"document.getElementById('ip').innerText=d.ip;"
"document.getElementById('pkt').innerText=d.pkt;"
"document.getElementById('uni').innerText=d.uni;"
"document.getElementById('leds').innerText=d.leds;"
"document.getElementById('fps').innerText=d.fps+' FPS';"
"if(!init){"
"document.getElementById('in_leds').value=d.leds;"
"document.getElementById('in_uni').value=d.uni;"
"document.getElementById('in_order').value=d.order;"
"init=true;}"
"});}"
"setInterval(upd,1000);upd();"
"</script></body></html>";

#endif

