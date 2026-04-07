#include <WiFi.h>
#include <WebServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <HTTPClient.h>
#include <ESPmDNS.h>

// ===== WIFI =====
const char* ssid = "MEDIACOM-17073";
const char* password = "NFR384Na54";

// ===== GOOGLE SHEETS =====
String url = "https://script.google.com/macros/s/AKfycbwRINxjyA_bSeVmouHvaM4__NPuWIFwJi2IiFmYMBI7DUFIShZkVCizvaSK-2l3LnSkZw/exec";

WebServer server(80);

// ===== PINES =====
#define TEMP_PIN 4
#define LDR_LUZ 35
#define LDR_TURB 32
#define RELAY_FOCO 22
#define RELAY_BOMBA 23

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

// ===== VARIABLES =====
float temperatura;
int luz;
int turbidez;

bool focoEncendido = false;
bool bombaEncendida = true;
bool modoManual = false;

// ===== UMBRALES =====
int umbral_bajo = 1700;
int umbral_alto = 2300;

// ===== TEMPERATURA =====
float temp_min = 26.0;
float temp_max = 32.0;

// ===== TURBIDEZ =====
int turbidez_optima_min = 500;
int turbidez_optima_max = 700;

// ===== BOMBA =====
unsigned long tiempoAnterior = 0;
unsigned long intervaloON = 900000;
unsigned long intervaloOFF = 1500000;

// ===== ENVIO DATOS =====
unsigned long ultimoEnvio = 0;
unsigned long intervaloEnvio = 300000; // 5 minutos

// ===== FUNCIONES =====
int leerLuz(){
  int suma=0;
  for(int i=0;i<10;i++){
    suma+=analogRead(LDR_LUZ);
  }
  return suma/10;
}

// ===== ESTADO CRECIMIENTO =====
String estadoCrecimiento(){
  if(turbidez >= turbidez_optima_min && turbidez <= turbidez_optima_max){
    return "optimo";
  }
  else if(turbidez > turbidez_optima_max){
    return "mejorable";
  }
  else{
    return "malo";
  }
}

// ===== ENVIO A GOOGLE SHEETS =====
void enviarDatosSheets(){

  if(WiFi.status() == WL_CONNECTED){

    HTTPClient http;

    String fullUrl = url +
      "?temp=" + String(temperatura) +
      "&luz=" + String(luz) +
      "&turb=" + String(turbidez) +
      "&bomba=" + String(bombaEncendida ? "ON" : "OFF") +
      "&foco=" + String(focoEncendido ? "ON" : "OFF");

    http.begin(fullUrl);
    http.GET();
    http.end();
  }
}

// ===== WEB =====
void handleRoot(){

String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>

<style>
body{margin:0;font-family:Arial;background:#000;color:#00ffcc;}
h1{text-align:center;}
.sidebar{position:fixed;left:0;top:0;width:180px;height:100%;background:#001f1f;padding:10px;}
.container{margin-left:190px;display:flex;flex-wrap:wrap;justify-content:center;}
.card{background:#002;border-radius:15px;padding:15px;margin:10px;width:140px;text-align:center;}
button{padding:10px;margin:5px;border:none;background:#00ffcc;color:black;border-radius:8px;}
canvas{background:white;margin:20px;border-radius:10px;}
@media(max-width:768px){
.sidebar{position:relative;width:100%;height:auto;text-align:center;}
.container{margin-left:0;}
}
.bubble{position:absolute;bottom:-50px;width:8px;height:8px;background:#00ffcc;border-radius:50%;animation:subir 10s infinite;opacity:0.2;}
@keyframes subir{0%{transform:translateY(0);}100%{transform:translateY(-100vh);}}
</style>

</head>

<body>

<div class="sidebar">
<h3>Valores Optimos</h3>
<p>Temp: 26-32</p>
<p>Luz: 2000-7000</p>
<p>Turbidez: 500-700</p>
</div>

<h1>Fotobiorreactor</h1>

<div class="container">
<div class="card">Temp: <span id="temp"></span></div>
<div class="card">Luz: <span id="luz"></span></div>

<div class="card">
Turbidez: <span id="turb"></span>
<div id="indicador" style="margin-top:10px;width:15px;height:15px;border-radius:50%;background:red;margin:auto;"></div>
</div>

<div class="card">Bomba: <span id="bomba"></span></div>
<div class="card">Foco: <span id="foco"></span></div>
<div class="card">Timer: <span id="timer"></span></div>
</div>

<div style="text-align:center;">
<button onclick="fetch('/bomba/on')">Bomba ON</button>
<button onclick="fetch('/bomba/off')">Bomba OFF</button>
<button onclick="fetch('/luz/on')">Foco ON</button>
<button onclick="fetch('/luz/off')">Foco OFF</button>
<button onclick="fetch('/modo/auto')">Modo Auto</button>
</div>

<canvas id="chart" width="300" height="150"></canvas>

<script>
const ctx=document.getElementById('chart').getContext('2d');

const chart=new Chart(ctx,{
type:'line',
data:{labels:[],datasets:[{label:'Temp',data:[]}]}
});

function actualizar(){
fetch('/data')
.then(r=>r.json())
.then(d=>{
temp.innerText=d.temp;
luz.innerText=d.luz;
turb.innerText=d.turb;
bomba.innerText=d.bomba;
foco.innerText=d.foco;
timer.innerText=d.timer;

if(d.estado === "optimo"){indicador.style.background="green";}
else if(d.estado === "mejorable"){indicador.style.background="yellow";}
else{indicador.style.background="red";}

let t=new Date().toLocaleTimeString();
chart.data.labels.push(t);
chart.data.datasets[0].data.push(d.temp);

if(chart.data.labels.length>10){
chart.data.labels.shift();
chart.data.datasets[0].data.shift();
}
chart.update();
});
}

setInterval(actualizar,3000);

// BURBUJAS
for(let i=0;i<20;i++){
let b=document.createElement("div");
b.className="bubble";
b.style.left=Math.random()*100+"%";
b.style.animationDuration=(5+Math.random()*10)+"s";
document.body.appendChild(b);
}
</script>

</body>
</html>
)rawliteral";

server.send(200,"text/html",html);
}

// ===== DATA =====
void handleData(){

unsigned long ahora = millis();
long restante;

if(bombaEncendida){
  restante = (intervaloON - (ahora - tiempoAnterior)) / 1000;
}else{
  restante = (intervaloOFF - (ahora - tiempoAnterior)) / 1000;
}

if(restante < 0) restante = 0;

String json="{";
json+="\"temp\":"+String(temperatura)+",";
json+="\"luz\":"+String(luz)+",";
json+="\"turb\":"+String(turbidez)+",";
json+="\"estado\":\""+estadoCrecimiento()+"\",";
json+="\"bomba\":\""+String(bombaEncendida?"ON":"OFF")+"\",";
json+="\"foco\":\""+String(focoEncendido?"ON":"OFF")+"\",";
json+="\"timer\":\""+String(restante)+"s\"";
json+="}";

server.send(200,"application/json",json);
}

// ===== CONTROL =====
void bombaOn(){ digitalWrite(RELAY_BOMBA,HIGH); bombaEncendida=true; tiempoAnterior=millis(); server.send(200,"text/plain","OK"); }
void bombaOff(){ digitalWrite(RELAY_BOMBA,LOW); bombaEncendida=false; tiempoAnterior=millis(); server.send(200,"text/plain","OK"); }
void luzOn(){ digitalWrite(RELAY_FOCO,HIGH); focoEncendido=true; modoManual=true; server.send(200,"text/plain","OK"); }
void luzOff(){ digitalWrite(RELAY_FOCO,LOW); focoEncendido=false; modoManual=true; server.send(200,"text/plain","OK"); }
void modoAuto(){ modoManual=false; server.send(200,"text/plain","OK"); }

// ===== SETUP =====
void setup(){
Serial.begin(115200);

sensors.begin();

pinMode(RELAY_FOCO,OUTPUT);
pinMode(RELAY_BOMBA,OUTPUT);

digitalWrite(RELAY_BOMBA,HIGH);

WiFi.begin(ssid,password);
while(WiFi.status()!=WL_CONNECTED){
delay(500);
}

// ===== mDNS =====
if (MDNS.begin("cultivo-spirulina")) {
  Serial.println("Accede a: http://cultivo-spirulina.local");
}

server.on("/",handleRoot);
server.on("/data",handleData);

server.on("/bomba/on",bombaOn);
server.on("/bomba/off",bombaOff);
server.on("/luz/on",luzOn);
server.on("/luz/off",luzOff);
server.on("/modo/auto",modoAuto);

server.begin();
tiempoAnterior=millis();
}

// ===== LOOP =====
void loop(){

server.handleClient();

luz=leerLuz();
turbidez=analogRead(LDR_TURB);
sensors.requestTemperatures();
temperatura=sensors.getTempCByIndex(0);

// FOCO SIN PARPADEO
if(!modoManual){

  if(temperatura < temp_min){
    if(!focoEncendido){
      digitalWrite(RELAY_FOCO, HIGH);
      focoEncendido = true;
    }
  }

  else if(temperatura <= temp_max){

    if(!focoEncendido && luz < umbral_bajo){
      digitalWrite(RELAY_FOCO, HIGH);
      focoEncendido = true;
    }
    else if(focoEncendido && luz > umbral_alto){
      digitalWrite(RELAY_FOCO, LOW);
      focoEncendido = false;
    }

  }

  else{
    if(focoEncendido){
      digitalWrite(RELAY_FOCO, LOW);
      focoEncendido = false;
    }
  }
}

// BOMBA
unsigned long ahora = millis();

if(bombaEncendida && ahora-tiempoAnterior>=intervaloON){
digitalWrite(RELAY_BOMBA,LOW);
bombaEncendida=false;
tiempoAnterior=ahora;
}
else if(!bombaEncendida && ahora-tiempoAnterior>=intervaloOFF){
digitalWrite(RELAY_BOMBA,HIGH);
bombaEncendida=true;
tiempoAnterior=ahora;
}

// ENVIO A SHEETS
if(millis() - ultimoEnvio > intervaloEnvio){
  enviarDatosSheets();
  ultimoEnvio = millis();
}

delay(1);
}