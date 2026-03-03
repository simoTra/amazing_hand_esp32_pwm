#ifndef HTML_PAGES_H
#define HTML_PAGES_H

#include <Arduino.h>

// Main web interface page stored in PROGMEM
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Amazing Hand Controller</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            margin: 10px;
            background: #f0f0f0;
        }
        .container {
            max-width: 600px;
            margin: 0 auto;
            background: white;
            padding: 15px;
            border: 1px solid #ccc;
        }
        h1 {
            text-align: center;
            font-size: 20px;
            margin: 0 0 10px 0;
        }
        .status {
            background: #e8e8e8;
            padding: 8px;
            margin-bottom: 15px;
            font-size: 13px;
        }
        .section {
            margin-bottom: 20px;
        }
        h2 {
            font-size: 16px;
            margin: 0 0 10px 0;
            border-bottom: 1px solid #ddd;
            padding-bottom: 5px;
        }
        .finger-grid {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 10px;
            margin-bottom: 10px;
        }
        .finger-card {
            border: 1px solid #ccc;
            padding: 10px;
            text-align: center;
        }
        .finger-card h3 {
            font-size: 14px;
            margin: 0 0 8px 0;
        }
        button {
            width: 100%;
            padding: 10px;
            margin: 3px 0;
            border: 1px solid #999;
            background: #fff;
            cursor: pointer;
            font-size: 14px;
        }
        button:active {
            background: #ddd;
        }
        .btn-open {
            background: #90EE90;
        }
        .btn-close {
            background: #FFB6B6;
        }
        .btn-group {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 5px;
            margin-bottom: 5px;
        }
        .calibration {
            background: #E3F2FD;
            padding: 10px;
            margin-top: 10px;
            display: none;
        }
        .calibration.active {
            display: block;
        }
        .servo-grid {
            display: grid;
            grid-template-columns: repeat(4, 1fr);
            gap: 5px;
            margin-bottom: 10px;
        }
        .servo-item {
            text-align: center;
            font-size: 12px;
        }
        .servo-item button {
            padding: 5px;
            font-size: 12px;
        }
        .message {
            padding: 8px;
            margin-top: 10px;
            display: none;
            font-size: 13px;
        }
        .message.show {
            display: block;
        }
        .message.success {
            background: #D4EDDA;
            border: 1px solid #C3E6CB;
        }
        .message.error {
            background: #F8D7DA;
            border: 1px solid #F5C6CB;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>Amazing Hand Controller</h1>
        
        <div class="status">
            Mode: <span id="mode">Normal</span> | 
            Uptime: <span id="uptime">--:--:--</span> | 
            Status: <span id="status">Connected</span>
        </div>

        <div class="section">
            <h2>Fingers</h2>
            <div class="finger-grid">
                <div class="finger-card">
                    <h3>Finger 1</h3>
                    <button class="btn-open" onclick="send('finger1 open')">Open</button>
                    <button class="btn-close" onclick="send('finger1 close')">Close</button>
                </div>
                <div class="finger-card">
                    <h3>Finger 2</h3>
                    <button class="btn-open" onclick="send('finger2 open')">Open</button>
                    <button class="btn-close" onclick="send('finger2 close')">Close</button>
                </div>
                <div class="finger-card">
                    <h3>Finger 3</h3>
                    <button class="btn-open" onclick="send('finger3 open')">Open</button>
                    <button class="btn-close" onclick="send('finger3 close')">Close</button>
                </div>
                <div class="finger-card">
                    <h3>Finger 4</h3>
                    <button class="btn-open" onclick="send('finger4 open')">Open</button>
                    <button class="btn-close" onclick="send('finger4 close')">Close</button>
                </div>
            </div>
        </div>

        <div class="section">
            <h2>Controls</h2>
            <div class="btn-group">
                <button onclick="send('open')">Open All</button>
                <button onclick="send('close')">Close All</button>
                <button onclick="send('center')">Center</button>
                <button onclick="send('middleFinger')">Middle finger</button>
                <button onclick="send('rockAndRoll')">R&R</button>
                <button onclick="send('wave')">Wave</button>
                <button onclick="send('play')">Play Demo</button>
                <button onclick="send('stop')">Stop Demo</button>
            </div>
        </div>

        <div class="section">
            <h2>Calibration</h2>
            <button onclick="send('cal')">Enter Calibration</button>
            
            <div class="calibration" id="cal">
                <h3 style="margin:0 0 10px 0; font-size:14px;">Servo Adjustment</h3>
                <div class="servo-grid">
                    <div class="servo-item">
                        <div>S0</div>
                        <button onclick="send('0-')">-</button>
                        <button onclick="send('0+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S1</div>
                        <button onclick="send('1-')">-</button>
                        <button onclick="send('1+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S2</div>
                        <button onclick="send('2-')">-</button>
                        <button onclick="send('2+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S3</div>
                        <button onclick="send('3-')">-</button>
                        <button onclick="send('3+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S4</div>
                        <button onclick="send('4-')">-</button>
                        <button onclick="send('4+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S5</div>
                        <button onclick="send('5-')">-</button>
                        <button onclick="send('5+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S6</div>
                        <button onclick="send('6-')">-</button>
                        <button onclick="send('6+')">+</button>
                    </div>
                    <div class="servo-item">
                        <div>S7</div>
                        <button onclick="send('7-')">-</button>
                        <button onclick="send('7+')">+</button>
                    </div>
                </div>
                <button onclick="send('test')">Test All</button>
                <button onclick="send('save')">Save & Exit</button>
                <button onclick="send('exit')">Exit</button>
            </div>
        </div>

        <div id="msg" class="message"></div>
    </div>

    <script>
        setInterval(updateStatus, 10000); // aggiorno lo stato ogni 10 secondi

        async function send(cmd) {
            try {
                const r = await fetch('/api/command', {
                    method: 'POST',
                    headers: {'Content-Type': 'application/x-www-form-urlencoded'},
                    body: 'cmd=' + encodeURIComponent(cmd)
                });
                const d = await r.json();
                showMsg(d.status === 'ok' ? 'OK: ' + cmd : 'Failed', d.status === 'ok' ? 'success' : 'error');
                setTimeout(updateStatus, 100);
            } catch(e) {
                showMsg('Error: ' + e.message, 'error');
            }
        }

        async function updateStatus() {
            try {
                const r = await fetch('/api/status');
                const d = await r.json();
                document.getElementById('mode').textContent = d.mode;
                document.getElementById('uptime').textContent = d.uptime;
                document.getElementById('status').textContent = 'Connected';
                document.getElementById('cal').className = 'calibration' + (d.mode === 'Calibration' ? ' active' : '');
            } catch(e) {
                document.getElementById('status').textContent = 'Disconnected';
            }
        }

        function showMsg(txt, type) {
            const m = document.getElementById('msg');
            m.textContent = txt;
            m.className = 'message ' + type + ' show';
            setTimeout(() => m.classList.remove('show'), 3000);
        }

        updateStatus();
    </script>
</body>
</html>
)rawliteral";

#endif // HTML_PAGES_H
