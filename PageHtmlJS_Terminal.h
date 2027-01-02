//********************************************************
// Page HTML et Javascript Import / Export configuration *
//********************************************************
const char *TerminalHtml = R"====(
  <!doctype html>
  <html><head><meta charset="UTF-8">
  <link rel="stylesheet" href="/commun.css">
  <style>
    
    #onglets2{display:block;}
    .Bparametres{border:inset 10px azure;}
    .Bterminal{border:inset 4px azure;}
    #terminal {
      background: black;
      color: #00ff80;
      height: 500px;
      overflow: auto;
      padding: 10px;
      font-family: monospace;
      white-space: pre-wrap;
      text-align: left;
      font-size:14px;
      border-radius:6px;
    }
    .Zone{width:100%;border:1px solid grey;border-radius:10px;margin-top:10px;background-color:rgba(30,30,30,0.8);padding:10px;} 
  </style>
  <title>Terminal</title>
  </head>
  <body onload="Init();">
  <div id="lesOnglets"></div>
  <h2>Terminal</h2>
  <div class="Zone">
    <div id="terminal"></div>


    <input id="cmd" type="text" placeholder="Commande..." style="width:80%;"
      onkeydown="if(event.key==='Enter') sendCmd()">

    <button onclick="sendCmd()">Envoyer</button>
    <button onclick="document.getElementById('terminal').textContent=''">
      Effacer
    </button>
  </div>
    
    <script>
        var BordsInverse=[".Bparametres",".Bterminal"]; 
        function Init(){
          SetHautBas();
          LoadParaFixe();
          connectTerminal();
        }
        
        //Terminal WebSocket
        let wsTerminal;

        function connectTerminal() {
          let LePort = 81;  //Websocket sur port 81
          wsTerminal = new WebSocket("ws://" + window.location.hostname + ":" + LePort + "/wsTerminal");
         

          wsTerminal.onmessage = function (event) {
            let t = document.getElementById('terminal');
            t.textContent += event.data;
            t.scrollTop = t.scrollHeight;
          };

          wsTerminal.onclose = function () {
            setTimeout(connectTerminal, 2000);
          };
        }
        function sendCmd() {
          let input = document.getElementById('cmd');

          if (wsTerminal && wsTerminal.readyState === WebSocket.OPEN) {
            wsTerminal.send(input.value + '\n');
            input.value = '';
          }
        }
        function SetParaFixe(){
          LoadParaVar(); 
          GID("Bwifi").style.display= (F.ESP32_Type!=10) ? "inline-block": "none";
          Set_Couleurs();
        }
        
        function AdaptationSource(){}
        
    </script>
    <br>
    <div id="pied"></div>
    <br>
    <script src="/ParaCommunJS"></script>
    <script src="/CommunCouleurJS"></script>
</body></html>
 
 )====";