// Halaman web yang tampil di HP. Tidak perlu diubah untuk mulai.
#pragma once
#include <Arduino.h>

const char HALAMAN[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Sensor Ruangan</title>
<style>
body{margin:0;padding:24px;background:#0F1B29;color:#fff;font-family:sans-serif;text-align:center}
h1{font-size:22px;margin:8px 0 20px}
.kotak{background:#1B2D42;border-radius:16px;padding:22px 12px;margin:0 auto 16px;max-width:420px}
.nama{font-size:16px;color:#B9C7D6}
.angka{font-size:64px;font-weight:bold;margin-top:6px}
#suhu{color:#FFD046}
#lembap{color:#35C4E8}
#status{font-size:16px;color:#B9C7D6}
.panas #status{color:#FF7A7E;font-weight:bold}
</style>
</head>
<body>
<h1>Sensor Ruangan / Room Sensor</h1>
<div class="kotak"><div class="nama">Suhu / Temperature</div>
<div class="angka"><span id="suhu">--</span> &deg;C</div></div>
<div class="kotak"><div class="nama">Kelembapan / Humidity</div>
<div class="angka"><span id="lembap">--</span> %</div></div>
<p id="status">Memuat / Loading</p>
<script>
function isi(id, teks) { document.getElementById(id).textContent = teks; }
function kosong(pesan) {
  isi("suhu", "--"); isi("lembap", "--"); isi("status", pesan);
  document.body.className = "";
}
async function ambil() {
  try {
    const d = await (await fetch("/data")).json();
    if (d.ok) {
      isi("suhu", d.suhu.toFixed(1));
      isi("lembap", d.lembap.toFixed(1));
      isi("status", d.alarm ? "TERLALU PANAS / TOO HOT" : "Normal");
      document.body.className = d.alarm ? "panas" : "";
    } else {
      kosong("Sensor tidak terbaca / No sensor reading");
    }
  } catch (e) {
    kosong("Terputus / Disconnected");
  }
  setTimeout(ambil, 3000);
}
ambil();
</script>
</body>
</html>)HTML";
