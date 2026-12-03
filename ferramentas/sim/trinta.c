/* trinta.c — os MODs 21 a 30 (1.0.7).
 *
 * POR QUE ESTE ARQUIVO EXISTE. A 1.0.7 levou o teto de 20 para 30 MODs. Quando o
 * alargamento ficou pronto, o portao fechou em 28/28 com os DOIS hashes de comportamento
 * INALTERADOS — os mesmos de todas as versoes desde a 1.0.0. Isso e, de um lado, a prova
 * de que nenhum dos MODs 1..20 mudou: as 28 arvores de despacho ganharam um ramo por fora
 * e o ramo antigo ficou identico byte a byte. De outro, e a confissao de que NADA no
 * portao toca os slots novos — o molde do portao tem 20 MODs e o fuzz exercita 17.
 *
 * Teste que nao consegue reprovar nao prova nada. Daqui sai o que faltava.
 *
 * Roda sobre o AVULSO, com 30 MODs escritos pelos proprios Set_Spvar_* antes do boot —
 * e nao nas variaveis DS_* direto, de proposito: assim as 6 arvores novas de SPVAR
 * tambem entram na conta. Os valores saem do spvars() do app (gera30b.js), nao da minha
 * mao, porque e o par app<->script que erra caro neste projeto.
 *
 *   MOD_01  STATIC sem ALFA, TOGGLE no CROSS, destino SQUARE
 *   MOD_02..20, 22..29  ocupados e inertes: existem para o Total_Inst chegar a 30 com os
 *           slots contiguos, que e o que o modelo exige
 *   MOD_21  STATIC sem ALFA, TOGGLE no CIRCLE, destino TRIANGLE   -> bit 20 do Msk_Run
 *           (STATIC e nao DIRECT porque sem ALFA o DIRECT nao tem valor para
 *           repassar: quem escreve destino sem fonte e o ramo FONTE_NENHUMA do
 *           STATIC. A primeira rodada desta conferencia descobriu isso)
 *   MOD_30  STATIC sem ALFA e SEM GATILHO, destino R1, ASSOC -> MOD_01. E um ORFAO
 *           adotado por ZETA, e e de proposito: o ULTIMO slot exercita o bit 29 em TRES
 *           mascaras (Msk_Orfao, Msk_Assoc, Msk_Run), nao so na de execucao.
 *
 * O que ele mede:
 *   1. Total_Inst chega a 30 (o laco do Count_Instances ia ate 20 escrito a mao)
 *   2. os tres Get_Spvar_* devolvem nos slots 21 e 30 o que os Set_ gravaram, e o slot
 *      20 — a FRONTEIRA entre o ramo antigo e o novo — continua intacto
 *   3. o MOD_21 responde ao gatilho (despacho por mascara no bit 20)
 *   4. o MOD_30 responde (bit 29), e responde por ZETA, nao por gatilho proprio
 *   5. o Shift_Mask_Del preserva uma referencia ao ultimo slot ao deletar o primeiro —
 *      esta e chamada DIRETO, porque e o conserto mais fino do alargamento: a mascara
 *      estava limitada a 20 bits (0xFFFFF) e truncaria tudo acima, exatamente como o
 *      0x7FFF truncava os MODs 16-21 numa versao anterior. A MESMA falha, uma largura
 *      adiante.
 *   6. o Print_Inst_Label imprime algo para os slots 21 e 30 (a escada ia ate 20)
 *
 * uso: trinta      sai 0 se tudo bate
 */
#include "gpcrt.h"
#include <string.h>
int IV[64], OV[64], PV[64], PT[64], RT=10, PVAR[128]; long OPS=0;
int RUMB=0, RUMBF=0, LEDS[4]; int SCREEN=0, CLS=0, PRINTS=0; long NGET=0, NSET=0;
void gpc_init(void); void gpc_main(void); int Switch_Mode(int m);
int Set_Spvar_A(int,int); int Set_Spvar_B(int,int); int Set_Spvar_C(int,int);
int Get_Spvar_A(int); int Get_Spvar_B(int); int Get_Spvar_C(int);
int Set_F1_Assoc(int,int); int Get_F1_Assoc(int);
int Shift_Mask_Del(int,int);
int Print_Inst_Label(int,int,int);
extern int Total_Inst;
extern int Cfg_Sujo;
static void step(int n){int i,t; for(t=0;t<n;t++){ for(i=0;i<64;i++){ if((IV[i]!=0)!=(PV[i]!=0))PT[i]=0; else PT[i]+=RT; OV[i]=IV[i]; } gpc_main(); for(i=0;i<64;i++)PV[i]=IV[i]; }}
static void tap(int b){IV[b]=100;step(2);IV[b]=0;step(2);}
/* os indices do gpcrt.h */
#define CROSS    6
#define CIRCLE   7
#define SQUARE   8
#define TRIANGLE 9
#define R1BTN    3
static int falhas=0;
static void ver(const char*n,int ok){printf("  %s  %s\n",ok?"ok ":"NAO",n); if(!ok)falhas++;}
int main(void){
  static const int SP[30][3]={
    {1073817603,-1525086948,-1241510176},   /* MOD_01 */
    {1073741827,-1525086948,-1241513984},   /* MOD_02 */
    {1073741827,-1525086948,-1241513984},   /* MOD_03 */
    {1073741827,-1525086948,-1241513984},   /* MOD_04 */
    {1073741827,-1525086948,-1241513984},   /* MOD_05 */
    {1073741827,-1525086948,-1241513984},   /* MOD_06 */
    {1073741827,-1525086948,-1241513984},   /* MOD_07 */
    {1073741827,-1525086948,-1241513984},   /* MOD_08 */
    {1073741827,-1525086948,-1241513984},   /* MOD_09 */
    {1073741827,-1525086948,-1241513984},   /* MOD_10 */
    {1073741827,-1525086948,-1241513984},   /* MOD_11 */
    {1073741827,-1525086948,-1241513984},   /* MOD_12 */
    {1073741827,-1525086948,-1241513984},   /* MOD_13 */
    {1073741827,-1525086948,-1241513984},   /* MOD_14 */
    {1073741827,-1525086948,-1241513984},   /* MOD_15 */
    {1073741827,-1525086948,-1241513984},   /* MOD_16 */
    {1073741827,-1525086948,-1241513984},   /* MOD_17 */
    {1073741827,-1525086948,-1241513984},   /* MOD_18 */
    {1073741827,-1525086948,-1241513984},   /* MOD_19 */
    {1073741827,-1525086948,-1241513984},   /* MOD_20 */
    {1073825795,-1525086948,-1241509632},   /* MOD_21 */
    {1073741827,-1525086948,-1241513984},   /* MOD_22 */
    {1073741827,-1525086948,-1241513984},   /* MOD_23 */
    {1073741827,-1525086948,-1241513984},   /* MOD_24 */
    {1073741827,-1525086948,-1241513984},   /* MOD_25 */
    {1073741827,-1525086948,-1241513984},   /* MOD_26 */
    {1073741827,-1525086948,-1241513984},   /* MOD_27 */
    {1073741827,-1525086948,-1241513984},   /* MOD_28 */
    {1073741827,-1525086948,-1241513984},   /* MOD_29 */
    {1073776643,-1525086948,-1241513984},   /* MOD_30 */
  };
  /* ZETA ASSOC do MOD_30 = 1 (bit 0 = o MOD_01) */
  int k;
  memset(PVAR,0,sizeof(PVAR));
  for(k=0;k<30;k++){ Set_Spvar_A(k+1,SP[k][0]); Set_Spvar_B(k+1,SP[k][1]); Set_Spvar_C(k+1,SP[k][2]); }
  gpc_init(); step(40); Switch_Mode(1); step(3);
  /* O ZETA entra DEPOIS do boot, e nao antes como as SPVARs. O Config_Zeta() do script
     avulso chama Zeta_Limpar() no init, que zera as tres mascaras de relacao dos 30
     slots — semear antes nao sobrevive. Semeando depois, resta marcar Cfg_Sujo para o
     Recalc_Mascaras refazer Msk_Orfao/Msk_Assoc na volta seguinte. (Primeira rodada
     desta conferencia reprovou exatamente aqui.) */
  Set_F1_Assoc(30, 1);        /* o ZETA do MOD_30 aponta para o MOD_01 (bit 0) */
  Cfg_Sujo = 1; step(3);

  /* --- 1. o boot conta os 30 --- */
  ver("Total_Inst chega a 30", Total_Inst==30);

  /* --- 2. os Get novos devolvem o que os Set gravaram --- */
  ver("as tres SPVARs do slot 21 vao e voltam",
      Get_Spvar_A(21)==SP[20][0] && Get_Spvar_B(21)==SP[20][1] && Get_Spvar_C(21)==SP[20][2]);
  ver("as tres SPVARs do slot 30 vao e voltam",
      Get_Spvar_A(30)==SP[29][0] && Get_Spvar_B(30)==SP[29][1] && Get_Spvar_C(30)==SP[29][2]);
  ver("o ZETA ASSOC do slot 30 vai e volta", Get_F1_Assoc(30)==1);
  ver("e o slot 20, na fronteira dos dois ramos, nao foi contaminado",
      Get_Spvar_A(20)==SP[19][0] && Get_Spvar_B(20)==SP[19][1] && Get_Spvar_C(20)==SP[19][2]);

  /* --- 3. o MOD_21 responde: bit 20 do despacho por mascara --- */
  ver("em repouso o TRIANGLE esta embaixo", OV[TRIANGLE]==0);
  tap(CIRCLE);
  ver("o MOD_21 sobe o TRIANGLE pelo seu TOGGLE", OV[TRIANGLE]==100);
  tap(CIRCLE);
  ver("e desce no segundo toque", OV[TRIANGLE]==0);

  /* --- 4. o MOD_30 responde, e por ZETA --- */
  ver("em repouso o R1 esta embaixo", OV[R1BTN]==0);
  tap(CROSS);
  ver("o MOD_01 sobe o SQUARE", OV[SQUARE]==100);
  ver("e o MOD_30, orfao no ultimo slot, sobe o R1 pelo ZETA ASSOC", OV[R1BTN]==100);
  tap(CROSS);
  ver("o MOD_01 desce o SQUARE", OV[SQUARE]==0);
  ver("e o MOD_30 cai junto", OV[R1BTN]==0);

  /* --- 5. a mascara aguenta a largura inteira ao deletar --- */
  /* uma mascara que referencia os slots 1, 2 e 30 (bits 0, 1 e 29); deletar a posicao 0
     (o slot 1) tem de deixar o 2 e o 30 descidos um, em 0 e 28 — e NAO perder o 30. */
  ver("Shift_Mask_Del desce o bit 29 em vez de trunca-lo",
      Shift_Mask_Del((1<<0)|(1<<1)|(1<<29), 0) == ((1<<0)|(1<<28)));
  ver("e preserva os bits abaixo do deletado",
      Shift_Mask_Del((1<<0)|(1<<5)|(1<<29), 5) == ((1<<0)|(1<<28)));

  /* --- 6. o rotulo dos slots novos existe --- */
  PRINTS=0; Print_Inst_Label(30, 0, 0);
  ver("Print_Inst_Label imprime o rotulo do slot 30", PRINTS>0);
  PRINTS=0; Print_Inst_Label(21, 0, 0);
  ver("e o do slot 21", PRINTS>0);

  printf("  %d falha(s)\n", falhas);
  return falhas ? 1 : 0;
}
