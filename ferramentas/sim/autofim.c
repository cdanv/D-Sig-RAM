/* autofim.c — o AUTO-FIM do DELTA STATIC (1.0.5).
 *
 * POR QUE ESTE ARQUIVO EXISTE. A 1.0.5 deu ao STATIC um prazo: vencido, ele solta o
 * destino sozinho. O recurso entrou sem variavel nova — o TEMPO mora nos bits 18-21 do
 * SPVAR_C (o LAT do TURBO) e o CRONOMETRO mora no DS_TrbSt_X_nn (a celula de estado do
 * TURBO). Reaproveitamento so e seguro enquanto ninguem le o campo do outro tipo, e isso
 * e uma afirmacao sobre o codigo inteiro, nao sobre uma funcao: e o tipo de coisa que
 * apodrece calada.
 *
 * Pior: o app poe lat:4 de padrao em QUALQUER MOD, entao os 11 MODs STATIC da biblioteca
 * do Daniel ja chegavam com 4 gravado nesses bits. Sem o guarda "um campo por tipo", os
 * onze passariam a se soltar sozinhos em 40 ms. E a mesma armadilha dos destinos
 * fantasma da 1.0.1 — e, como ela, so aparece em dados REAIS, nunca num MOD novo.
 *
 * Quando este arquivo foi escrito, as 27 verificacoes do portao passavam com os dois
 * hashes de comportamento INALTERADOS: nenhuma delas tocava no recurso novo.
 *
 * O que ele mede, com o relogio do simulador (get_rtime = RT = 10 ms por quadro):
 *   1. um STATIC com AUTO-FIM de 250 ms sobe, fica de pe, e CAI sozinho no prazo
 *   2. o controle — o mesmo MOD com AUTO-FIM em OFF — NAO cai, nem muito depois
 *   3. um acionamento novo dentro da janela RENOVA o prazo
 *   4. depois de cair sozinho, ele volta a subir no acionamento seguinte
 *
 * REPROVA se o Estatc_Autofim sair, se o prazo for ignorado, se o OFF deixar de ser OFF,
 * se a renovacao sumir ou se o MOD morrer para sempre depois do primeiro auto-fim.
 *
 * uso: autofim     sai 0 se tudo bate
 */
#include "gpcrt.h"
#include <string.h>
int IV[64], OV[64], PV[64], PT[64], RT=10, PVAR[128]; long OPS=0;
int RUMB=0, RUMBF=0, LEDS[4]; int SCREEN=0, CLS=0, PRINTS=0; long NGET=0, NSET=0;
void gpc_init(void); void gpc_main(void); int Switch_Mode(int m);
extern int DS_A_01, DS_B_01, DS_C_01, DS_A_02, DS_B_02, DS_C_02;
extern int Total_Inst;
static void step(int n){int i,t; for(t=0;t<n;t++){ for(i=0;i<64;i++){ if((IV[i]!=0)!=(PV[i]!=0))PT[i]=0; else PT[i]+=RT; OV[i]=IV[i]; } gpc_main(); for(i=0;i<64;i++)PV[i]=IV[i]; }}
static void tap(int b){IV[b]=100;step(2);IV[b]=0;step(2);}   /* 4 quadros = 40 ms */
#define CIRCLE 7
#define CROSS  6
#define SQUARE 8
#define L1BTN  0
static int falhas=0;
static void ver(const char*n,int ok){printf("  %s  %s\n",ok?"ok ":"NAO",n); if(!ok)falhas++;}
int main(void){
  /* MOD_01: STATIC sem ALFA, TOGGLE no CIRCLE, destino SQUARE, AUTO-FIM 250 ms (idx 12).
     MOD_02: o CONTROLE — TOGGLE no CROSS, destino L1, AUTO-FIM em OFF.
     Os seis inteiros saem do spvars() do PROPRIO app (ferramentas/gera_sp.js), nao da
     minha mao: assim esta verificacao mede o par app<->script, que e onde moram os bugs
     mais caros deste projeto. */
  memset(PVAR,0,sizeof(PVAR));
  DS_A_01=1073817603; DS_B_01=-1525086948; DS_C_01=-1240723200;
  DS_A_02=1073752067; DS_B_02=-1525086948; DS_C_02=-1241510176;
  gpc_init(); step(40); Switch_Mode(1); step(3);
  ver("os dois MODs entraram", Total_Inst==2);

  /* --- 1. sobe, fica de pe, e cai sozinho no prazo --- */
  tap(CIRCLE);                       /* 40 ms consumidos no proprio toque */
  ver("o CIRCLE liga o STATIC e o SQUARE sobe", OV[SQUARE]==100);
  step(10);                          /* +100 ms -> ~140 ms: ainda dentro da janela */
  ver("a 140 ms ainda esta de pe", OV[SQUARE]==100);
  step(16);                          /* +160 ms -> ~300 ms: passou dos 250 */
  ver("passado o prazo, o SQUARE CAIU sozinho", OV[SQUARE]==0);

  /* --- 2. o controle: OFF e OFF --- */
  tap(CROSS);
  ver("o CROSS liga o STATIC de controle e o L1 sobe", OV[L1BTN]==100);
  step(60);                          /* 600 ms, mais que o dobro do prazo do outro */
  ver("com AUTO-FIM em OFF ele NAO cai", OV[L1BTN]==100);
  tap(CROSS);
  ver("e o gatilho ainda o desliga normalmente", OV[L1BTN]==0);

  /* --- 3. volta a subir depois de ter caido sozinho --- */
  tap(CIRCLE);
  ver("depois do auto-fim ele volta a subir", OV[SQUARE]==100);

  /* --- 4. um acionamento novo dentro da janela RENOVA o prazo --- */
  step(10);                          /* ~140 ms de janela gasta */
  ver("a 140 ms da segunda subida ainda esta de pe", OV[SQUARE]==100);
  tap(CIRCLE); tap(CIRCLE);          /* desliga e liga: acionamento novo, relogio zerado */
  ver("reacionado, esta de pe outra vez", OV[SQUARE]==100);
  step(10);                          /* +100 ms. Sem renovacao ja teria vencido */
  ver("100 ms depois do reacionamento continua de pe: o prazo RENOVOU", OV[SQUARE]==100);
  step(16);
  ver("e vence de novo quando a janela NOVA se esgota", OV[SQUARE]==0);

  printf("  %d falha(s)\n", falhas);
  return falhas ? 1 : 0;
}
