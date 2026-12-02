/* delta.c — a tela do DELTA no OLED: tipo e destinos, navegada pelo controle (1.0.1).
 *
 * POR QUE ESTE ARQUIVO EXISTE. Na 1.0.1 o DIRECT e o STATIC passaram de QUATRO destinos
 * para DOIS. O campo de bits nao mudou: segue o pack de 19^4 em 17 bits, compartilhado
 * com o TURBO, que mantem os quatro passos. Quem mudou foi o que cada tipo pode gravar
 * nele — e uma regra que vive em DOIS lugares, a tela e o Commit, com um terceiro
 * (o Dst_Mask) desempacotando os quatro para TODOS os tipos.
 *
 * Isso cria uma falha especifica que nenhuma verificacao existente pegaria: um MOD que
 * era TURBO com quatro destinos e virou DIRECT. A tela mostra dois, o usuario nao tem
 * como enxergar nem desligar os outros dois, e o Dst_Mask continua acendendo os quatro.
 * O destino fantasma. E por isso que o Commit_Wz_Tipo ZERA os passos 3 e 4 fora do
 * TURBO, e e isso que este arquivo prova.
 *
 * O que ele navega, como uma pessoa navegaria:
 *   1. cria um MOD do zero, chega ao DELTA (104) e poe o tipo em TURBO
 *   2. na tela de destinos (105) preenche os QUATRO passos
 *   3. volta ao 104, troca o tipo para DIRECT e confere que os passos 3 e 4 ZERARAM
 *      — e que os passos 1 e 2 SOBREVIVERAM
 *   4. na tela do DIRECT o cursor para na SEGUNDA linha: desce duas vezes e da a volta,
 *      sem nunca alcancar a terceira
 *   5. de volta ao TURBO o cursor volta a alcancar os onze itens
 *
 * REPROVA se o guard do Commit_Wz_Tipo sair (passo 3) ou se o limite do cursor da tela
 * de DIRECT/STATIC voltar a 3 (passo 4).
 *
 * uso: delta       sai 0 se tudo bate
 */
#include "gpcrt.h"
#include <string.h>
int IV[64], OV[64], PV[64], PT[64], RT=10, PVAR[128]; long OPS=0;
int RUMB=0, RUMBF=0, LEDS[4]; int SCREEN=0, CLS=0, PRINTS=0; long NGET=0, NSET=0;
void gpc_init(void); void gpc_main(void); int Switch_Mode(int m);
int Get_Combo_Dst(int num, int passo);
extern int MenuDin, Wz_SubCursor, Wz_Tipo, Total_Inst;
extern int Wz_Cmb_D1, Wz_Cmb_D2, Wz_Cmb_D3, Wz_Cmb_D4;
static void step(int n){int i,t; for(t=0;t<n;t++){ for(i=0;i<64;i++){ if((IV[i]!=0)!=(PV[i]!=0))PT[i]=0; else PT[i]+=RT; OV[i]=IV[i]; } gpc_main(); for(i=0;i<64;i++)PV[i]=IV[i]; }}
static void tap(int b){IV[b]=100;step(2);IV[b]=0;step(2);}
#define R1 3
#define OPT 16
#define X 6
#define LT 12
#define RTB 13
#define UP 10
#define DN 11
#define L1 0
static int falhas=0;
static void ver(const char*n,int ok){printf("  %s  %s\n",ok?"ok ":"NAO",n); if(!ok)falhas++;}
int main(void){
  int i, maior;
  memset(PVAR,0,sizeof(PVAR));
  gpc_init(); step(40); Switch_Mode(1); step(3);
  /* --- 1. criar um MOD e chegar ao DELTA --- */
  IV[R1]=100; tap(OPT); IV[R1]=0; step(3);
  ver("R1+OPTIONS abre a lista (MenuDin 1)", MenuDin==1);
  ver("sem persistencia o script nasce sem MOD nenhum", Total_Inst==0);
  tap(X); ver("X no [+] cria o MOD_01", Total_Inst==1);
  tap(X); ver("X de novo entra nele, nos DOMINIOS (36)", MenuDin==36);
  tap(R1); tap(R1); tap(R1);
  ver("R1 3x vai do PL_HAB a lista do GAMA (102)", MenuDin==102);
  tap(R1); ver("R1 vai ao DELTA, tela de tipo (104)", MenuDin==104);
  ver("um MOD novo nasce DIRECT", Wz_Tipo==0);
  /* --- 2. TURBO, e os quatro passos preenchidos --- */
  tap(RTB); tap(RTB);
  ver("RIGHT 2x poe o tipo em TURBO", Wz_Tipo==2);
  tap(X); ver("X abre a tela de destinos (105)", MenuDin==105);
  ver("a tela abre no topo", Wz_SubCursor==0);
  /* no TURBO: 0 LAT, 1 MODO, 2 CICLOS, 3 D1, 4 T1, 5 D2, 6 T2, 7 D3, 8 T3, 9 D4, 10 T4 */
  for(i=0;i<3;i++) tap(DN);
  ver("DOWN 3x chega ao passo 1 (indice 3)", Wz_SubCursor==3);
  tap(RTB);            ver("RIGHT poe destino no passo 1", Wz_Cmb_D1==1);
  tap(DN); tap(DN); tap(RTB); ver("passo 2 tambem", Wz_Cmb_D2==1);
  tap(DN); tap(DN); tap(RTB); ver("passo 3 tambem", Wz_Cmb_D3==1);
  tap(DN); tap(DN); tap(RTB); ver("passo 4 tambem", Wz_Cmb_D4==1);
  /* o cursor do TURBO alcanca os onze itens */
  maior = Wz_SubCursor; tap(DN); tap(DN);
  ver("no TURBO o cursor passa do indice 9", maior==9 && Wz_SubCursor!=9);
  tap(L1); ver("L1 volta a tela de tipo (104)", MenuDin==104);
  ver("os QUATRO passos foram gravados no MOD",
      Get_Combo_Dst(1,1)==1 && Get_Combo_Dst(1,2)==1 &&
      Get_Combo_Dst(1,3)==1 && Get_Combo_Dst(1,4)==1);
  /* --- 3. TURBO -> DIRECT: os passos 3 e 4 tem de ZERAR --- */
  tap(LT); tap(LT);
  ver("LEFT 2x volta o tipo para DIRECT", Wz_Tipo==0);
  tap(X); ver("X reabre a tela de destinos (105)", MenuDin==105);
  ver("o passo 3 ZEROU ao sair do TURBO", Get_Combo_Dst(1,3)==0);
  ver("o passo 4 ZEROU ao sair do TURBO", Get_Combo_Dst(1,4)==0);
  ver("e as saidas 1 e 2 SOBREVIVERAM",
      Get_Combo_Dst(1,1)==1 && Get_Combo_Dst(1,2)==1);
  ver("o wizard tambem recarregou os passos 3 e 4 zerados",
      Wz_Cmb_D3==0 && Wz_Cmb_D4==0);
  /* --- 4. a tela do DIRECT para na segunda linha --- */
  ver("a tela do DIRECT abre no topo", Wz_SubCursor==0);
  tap(DN); ver("DOWN vai a saida 2", Wz_SubCursor==1);
  tap(DN); ver("DOWN de novo DA A VOLTA: nao existe saida 3", Wz_SubCursor==0);
  tap(UP); ver("UP do topo vai a saida 2, nao a uma quarta linha", Wz_SubCursor==1);
  /* e o RIGHT na segunda linha mexe na saida 2, nunca na 3 */
  tap(RTB);
  ver("RIGHT na saida 2 mexe nela", Wz_Cmb_D2==2);
  ver("e nao tocou na saida 3", Wz_Cmb_D3==0);
  /* --- 5. de volta ao TURBO o cursor volta a alcancar os onze --- */
  tap(L1); step(3);
  tap(RTB); tap(RTB); ver("tipo de novo em TURBO", Wz_Tipo==2);
  tap(X); step(3);
  for(i=0;i<9;i++) tap(DN);
  ver("no TURBO o cursor alcanca o indice 9 outra vez", Wz_SubCursor==9);
  printf("  %d falha(s)\n", falhas);
  return falhas ? 1 : 0;
}
