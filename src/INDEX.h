#ifndef INDEX_H
#define INDEX_H
const char *HTML_CONTENT = R"=====(<!DOCTYPE html>
<html>
<head>
  <title>ESP8266 Джойстик</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      margin: 0;
      padding: 20px;
      background: #f0f0f0;
    }
    #joystick {
      width: 200px;
      height: 200px;
      background: #ddd;
      border-radius: 50%;
      margin: 50px auto;
      position: relative;
      touch-action: none;
      border: 2px solid #aaa;
    }
    #joystick-knob {
      width: 60px;
      height: 60px;
      background: #0077cc;
      border-radius: 50%;
      position: absolute;
      top: 70px;
      left: 70px;
      cursor: pointer;
      box-shadow: 0 2px 6px rgba(0,0,0,0.3);
    }
    h2 {
      color: #333;
    }
    #values {
      margin-top: 20px;
      font-size: 1.2em;
      color: #555;
    }
  </style>
</head>
<body>
<div class="container">
      
  <h2>Виртуальный джойстик</h2>
  <div id="joystick">
    <div id="joystick-knob"></div>
  </div>
  <div id="values">X: 0, Y: 0</div>

  <script>
    const joystick = document.getElementById('joystick');
    const knob = document.getElementById('joystick-knob');
    const values = document.getElementById('values');
    
    let isDragging = false;
    const radius = joystick.offsetWidth / 2;
    const knobRadius = knob.offsetWidth / 2;
    const centerX = radius;
    const centerY = radius;

    // WebSocket для отправки данных
    const ws = new WebSocket('ws://' + window.location.hostname + ':81/');
    ws.onopen = () => console.log('WebSocket соединён');

    function sendPosition(x, y) {
      ws.send(JSON.stringify({ x: x, y: y }));
      values.textContent = `X: ${x}, Y: ${y}`;
    }

    // Ограничение положения в пределах джойстика
    function clamp(value, min, max) {
      return Math.min(Math.max(value, min), max);
    }

    // Перемещение джойстика
    function moveKnob(x, y) {
      const dx = x - centerX;
      const dy = y - centerY;
      const dist = Math.sqrt(dx*dx + dy*dy);
      const maxDist = radius - knobRadius;

      let nx, ny;
      if (dist > maxDist) {
        const angle = Math.atan2(dy, dx);
        nx = Math.round(centerX + maxDist * Math.cos(angle));
        ny = Math.round(centerY + maxDist * Math.sin(angle));
      } else {
        nx = x;
        ny = y;
      }

      const relativeX = ((nx - centerX) / maxDist) * 10;
      const relativeY = ((ny - centerY) / maxDist) * 10;

      knob.style.left = (nx - knobRadius) + 'px';
      knob.style.top = (ny - knobRadius) + 'px';

      sendPosition(Math.round(relativeX), Math.round(relativeY));
    }

    // События мыши
    knob.addEventListener('mousedown', (e) => {
      isDragging = true;
      e.preventDefault();
    });

    document.addEventListener('mousemove', (e) => {
      if (isDragging) {
        const rect = joystick.getBoundingClientRect();
        moveKnob(e.clientX - rect.left, e.clientY - rect.top);
      }
    });

    document.addEventListener('mouseup', () => {
      if (isDragging) {
        isDragging = false;
        knob.style.left = (centerX - knobRadius) + 'px';
        knob.style.top = (centerY - knobRadius) + 'px';
        sendPosition(0, 0);
      }
    });

    // События для сенсорных экранов
    knob.addEventListener('touchstart', (e) => {
      e.preventDefault();
      isDragging = true;
    });

    document.addEventListener('touchmove', (e) => {
      if (isDragging) {
        const rect = joystick.getBoundingClientRect();
        const touch = e.touches[0];
        moveKnob(touch.clientX - rect.left, touch.clientY - rect.top);
      }
    });

    document.addEventListener('touchend', () => {
      if (isDragging) {
        isDragging = false;
        knob.style.left = (centerX - knobRadius) + 'px';
        knob.style.top = (centerY - knobRadius) + 'px';
        sendPosition(0, 0);
      }
    });
  </script>
</body>
</html>
)=====";
#endif  // INDEX_H
