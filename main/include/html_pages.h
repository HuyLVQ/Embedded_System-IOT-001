#ifndef __HTML_PAGES__
#define __HTML_PAGES__

#pragma once

#include <Arduino.h>

const String SETTINGS_PAGE = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 - Cấu hình Wi-Fi</title>
  <style>
    body{font-family:Segoe UI,Arial,sans-serif;background:#f0f2f5;color:#333;margin:0;height:100vh;
         display:flex;flex-direction:column;align-items:center;justify-content:center;}
    .logo{width:220px;height:90px;object-fit:contain;margin-bottom:25px;background:#fff;border-radius:20px;
          box-shadow:0 4px 15px rgba(0,0,0,0.2);padding:10px;}
    .container{background:linear-gradient(135deg,#1e90ff,#00bfff);padding:40px;border-radius:20px;
               box-shadow:0 8px 32px rgba(0,0,0,0.2);width:90%;max-width:420px;color:#fff;}
    h1{font-size:2em;margin-bottom:20px;text-align:center;}
    input,button{width:100%;padding:14px;margin:10px 0;border:none;border-radius:12px;font-size:1.1em;}
    input{background:rgba(255,255,255,0.9);color:#333;}
    button{background:#00ffcc;color:#000;font-weight:bold;cursor:pointer;transition:0.3s;}
    button:hover{background:#00e6b3;transform:scale(1.03);}
    #msg{margin-top:15px;font-weight:bold;text-align:center;min-height:24px;}
    .back{margin-top:20px !important;background:#fff !important;color:#007bff !important;}
    .back:hover{background:#f0f8ff !important;}
  </style>
</head>
<body>
  <img src="E:/16_Embedded_System_LAB/ASSIGNMENT/Assigment_002/main/image/logo.png" alt="Logo" class="logo">
  <div class="container">
    <h1>⚙️ Cấu hình Wi-Fi</h1>
    <form id="wifiForm">
      <input type="text" id="ssid" placeholder="Tên Wi-Fi (SSID)" required autocomplete="off">
      <input type="password" id="pass" placeholder="Mật khẩu (để trống nếu không có)">
      <button type="submit">Kết nối Wi-Fi</button>
    </form>
    <div id="msg"></div>
    <button class="back" onclick="window.location.href='/'">← Trang chủ</button>
  </div>

  <script>
    const msg = document.getElementById('msg');
    document.getElementById('wifiForm').onsubmit = function(e) {
      e.preventDefault();
      const ssid = document.getElementById('ssid').value.trim();
      const pass = document.getElementById('pass').value;
      if (!ssid) return;

      msg.style.color = '#ffff00';
      msg.textContent = 'Đang kết nối...';

      fetch(`/connect?ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}`)
        .then(r => r.text())
        .then(text => {
          msg.style.color = '#00ff00';
          msg.textContent = 'Kết nối thành công! Đang chuyển...';

          // Auto redirect to main page after success
          setTimeout(() => {
            window.location.href = '/';
          }, 2000);
        })
        .catch(err => {
          msg.style.color = '#ff0066';
          msg.textContent = 'Lỗi kết nối! Quay lại AP sau 10s...';
          console.error(err);

          // If connection fails, ESP will restart AP mode → page will reload automatically
          // Or force reload after 12s
          setTimeout(() => {
            window.location.reload();
          }, 12000);
        });
    };
  </script>
</body>
</html>
)rawliteral";

// This is the real main dashboard (you probably already have one — just make sure it's defined as HOME_PAGE)
const String HOME_PAGE = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 Dashboard</title>
  <style>
    body{font-family:Segoe UI,Arial,sans-serif;background:#f2f3f5;color:#333;margin:0;padding:20px;}
    .container{max-width:500px;margin:auto;background:white;border-radius:15px;padding:20px;box-shadow:0 4px 20px rgba(0,0,0,0.1);}
    h1{text-align:center;color:#1e90ff;}
    .sensor{margin:15px 0;font-size:1.3em;}
    .value{font-weight:bold;color:#00bfae;}
    button{display:block;margin:20px auto;padding:12px 30px;background:#1e90ff;color:white;border:none;border-radius:50px;font-size:1.1em;cursor:pointer;}
    button:hover{background:#007acc;}
  </style>
</head>
<body>
  <div class="container">
    <h1>ESP32 Sensor Dashboard</h1>
    <div class="sensor">Nhiệt độ: <span class="value" id="temp">--</span> °C</div>
    <div class="sensor">Độ ẩm: <span class="value" id="hum">--</span> %</div>
    <div class="sensor">Quang thông: <span class="value" id="flux">--</span> lux</div>
    <div class="sensor">Modbus: <span class="value" id="modbus">--</span></div>
    <button onclick="window.location='/settings'">Cấu hình Wi-Fi ⚙️</button>
  </div>

  <script>
    function updateSensors() {
      fetch('/sensors')
        .then(r => r.json())
        .then(data => {
          document.getElementById('temp').textContent = data.temp.toFixed(2);
          document.getElementById('hum').textContent = data.hum.toFixed(2);
          document.getElementById('flux').textContent = data.flux.toFixed(2);
          document.getElementById('modbus').textContent = data.modbus.toFixed(2);
        })
        .catch(() => {
          document.querySelectorAll('.value').forEach(el => el.textContent = 'Offline');
        });
    }
    updateSensors();
    setInterval(updateSensors, 1000);
  </script>
</body>
</html>
)rawliteral";

#endif