#ifndef HTML_H
#define HTML_H

#include <Arduino.h>

// We pack the layout inside PROGMEM array to preserve actice ESP32 SRAM capacity [INDEX]
const char html_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
    <head>
        <meta charset="UTF-8">
        <meta name="viewport" content="width=device-width,initial-scale=1">
        <title>Page Title</title>
        <script>
            function toggle() {
                fetch('/toggle').then(r => r.json()).then(d => {
                    document.getElementById('b').innerText = d.status ? 'ON' : 'OFF';
                    document.getElementById('b').style.background = d.status ? '#3f3' : '#222';
                    document.getElementById('b').style.color = d.status ? '#000' : '#3f3';
                });
            }
        </script>
    </head>
    <body style="background:#030704;color:#3f3;text-align:center;font-family:monospace;padding-top:50px;">
        <h1>Heading</h1>
        <p style="color:#22cc22;">> Target Output: GPIO 25</p>
        <br>
        <button id="b" style="padding:20px 40px; font-size:24px; background:#222; color:#3f3; border:2px solid #3f3; cursor:pointer; font-weight:bold; font-family:inherit;" onclick="toggle()">OFF</button>
    </body>
</html>
)rawliteral";

#endif