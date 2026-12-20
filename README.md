# Projeto Helios

O projeto Helios é um ambiente completo contendo arquivos de hardware, firmware e software para a supervisão e controle
de um sistema solar _off-grid_ composto por controladores _Epever Tracer_ e BMSs da marca JK.

## Proposta

O sistema solar possui um total de dois controladores _Epever_ (que podem ser acessados utilizando Modbus) e três
controladores de carga (BMS) da marca JK (que podem ser acessados via UART com um _header_ customizado). Estes dados são
coletados através de um _worker_ ESP32 descrito pelo [hardware](./hardware) e [firmware](./firmware) contidos nos seus
respectivos diretórios.

Os dados são então processados e disponibilizados através de um aplicativo _companion_ contido no diretório
[companion](./companion).
