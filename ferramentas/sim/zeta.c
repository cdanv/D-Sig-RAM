/* zeta.c — o ZETA diante de deletar, reordenar e religar (D-Sig RAM).
 *
 * ESTE ARQUIVO MUDOU DE PERGUNTA. Ate a D-Sig 1.0.28 ele provava que o ZETA SOBREVIVIA
 * ao desligamento: a EEPROM atravessava num arquivo, e o teste comparava "depois" com
 * "religado" para pegar o bug em que a tabela do app era reaplicada por posicao fixa e
 * cada relacao passava a apontar para o MOD errado.
 *
 * Sem EEPROM essa pergunta nao existe mais, e a antiga passaria POR CONSTRUCAO — um
 * teste que nao consegue reprovar. Foram duas perguntas novas, e as duas reprovam se
 * alguem mexer no lugar errado:
 *
 *   1. COERENCIA NA SESSAO. Deletar e reordenar remapeiam as mascaras em RAM
 *      (Ajustar_Refs, Compactar_Lista, Swap_Refs, Swap_Ind). Isso continua sendo
 *      trabalho de verdade, e o erro tipico e deixar uma relacao apontando para um slot
 *      que nao existe mais. A fase A e a C conferem que nenhum bit aceso passa do
 *      Total_Inst — invariante que nao precisa de modelo para ser julgada.
 *
 *   2. RELIGAR DESCARTA O QUE FOI MEXIDO NO APARELHO. Esta e a promessa central da
 *      arquitetura: nada persiste, entao um ciclo de energia devolve exatamente o que o
 *      app gerou. Exige-se "religado == antes" E "religado != depois".
 *
 * SAO DOIS PROCESSOS porque chamar gpc_init() duas vezes no mesmo processo deixaria as
 * globais do script vivas — e e a morte delas que caracteriza o desligamento.
 *
 * E A FASE B CONTINUA CARREGANDO O ARQUIVO DE PVAR, embora nada escreva nele. Isso parece
 * sobra e e o contrario: e o que torna a afirmacao FALSIFICAVEL. Sem o arquivo, "antes" e
 * "religado" sao dois boots limpos do mesmo script e sao iguais por construcao — a
 * verificacao passaria sempre, inclusive num script que voltasse a gravar na EEPROM.
 * Carregando o arquivo, um set_pvar reintroduzido faz a delecao atravessar: "religado"
 * passa a bater com "depois" em vez de "antes", e a verificacao reprova. O canal tem de
 * existir para que se possa provar que ninguem passa por ele.
 *
 * uso: zeta A <slot> <arquivo_ignorado>
 *      zeta B
 *      zeta C <a> <b> <arquivo_ignorado>
 */
#include "gpcrt.h"
#include <string.h>
int IV[64], OV[64], PV[64], PT[64], RT=10, PVAR[128]; long OPS=0;
int RUMB=0, RUMBF=0, LEDS[4];
int SCREEN=0, CLS=0, PRINTS=0;
long NGET=0, NSET=0;
void gpc_init(void); void gpc_main(void); int Switch_Mode(int m);
int Get_F1_Excl(int n); int Get_F1_Assoc(int n); int Get_F1_Bloq(int n);
int Get_Fin(int n); int Get_Blok(int n);
extern int Total_Inst, MenuDin, MenuCursor;

#define L2 1
#define R1 3
#define X  6
#define TRI 9
#define DN 11
#define OPT 16

static void step(int n){int i,t; for(t=0;t<n;t++){
  for(i=0;i<64;i++){ if((IV[i]!=0)!=(PV[i]!=0))PT[i]=0; else PT[i]+=RT; OV[i]=IV[i]; }
  gpc_main();
  for(i=0;i<64;i++)PV[i]=IV[i]; }}
static void tap(int b){IV[b]=1;step(2);IV[b]=0;step(2);}

static void imprime(const char *rot){
  int n;
  for(n=1;n<=21;n++){
    int e=Get_F1_Excl(n), a=Get_F1_Assoc(n), b=Get_F1_Bloq(n);
    /* 1.0.18: o FINALIZA e o BLOK tambem sao por slot e tambem tem de acompanhar o MOD.
       Ficavam de fora desta fotografia, e por isso o portao aprovou durante oito versoes
       um delete que deixava os dois para tras. */
    int fi=(n<=20)?Get_Fin(n):0, bk=(n<=20)?Get_Blok(n):0;
    if(e||a||b||fi||bk) printf("%s slot=%02d excl=%d assoc=%d bloq=%d fin=%d blok=%d\n", rot, n, e, a, b, fi, bk);
  }
  printf("%s TOTAL=%d\n", rot, Total_Inst);
}

/* Nenhuma relacao pode apontar para um slot que nao existe. O bit i de uma mascara e o
   MOD i+1, entao "aceso acima do Total_Inst" e exatamente uma referencia solta — o que
   um remapeamento mal feito deixa para tras. Sem modelo e sem tabela esperada: a
   invariante se julga sozinha. */
static void coerencia(const char *rot){
  int n,i,ruins=0;
  for(n=1;n<=20;n++){
    int m[3]; m[0]=Get_F1_Excl(n); m[1]=Get_F1_Assoc(n); m[2]=Get_F1_Bloq(n);
    for(i=0;i<3;i++){
      int b;
      for(b=0;b<32;b++) if((m[i]>>b)&1) if(b+1>Total_Inst){
        printf("%s SOLTA slot=%02d mascara=%d alvo=%d total=%d\n", rot, n, i, b+1, Total_Inst);
        ruins++;
      }
    }
  }
  printf("%s COERENCIA=%d\n", rot, ruins==0);
}

int main(int argc, char **argv){
  if(argc<3){ fprintf(stderr,"uso: zeta A <slot> <pvar> | zeta B <pvar> | zeta C <a> <b> <pvar>\n"); return 2; }

  if(argv[1][0]=='B'){
    /* O ciclo de energia. O arquivo e carregado de proposito: ele e o unico canal por
       onde algo PODERIA atravessar, e carregar um canal vazio e o que prova que ele esta
       vazio. Ver o cabecalho. */
    FILE *f=fopen(argv[2],"rb");
    if(!f){ fprintf(stderr,"nao abriu %s\n",argv[2]); return 2; }
    if(fread(PVAR,sizeof(int),128,f)!=128){ fclose(f); fprintf(stderr,"pvar curto\n"); return 2; }
    fclose(f);
    gpc_init(); step(3); Switch_Mode(1); step(30);
    imprime("reboot");
    return 0;
  }

  if(argv[1][0]=='C'){                     /* reordenar: troca dois slots */
    int a=atoi(argv[2]), b=atoi(argv[3]); const char *arq=argv[4];
    memset(PVAR,0,sizeof(PVAR));
    gpc_init(); step(3); Switch_Mode(1); step(30);
    imprime("antes");
    IV[R1]=1; tap(OPT); IV[R1]=0; step(3);
    if(MenuDin!=1){ fprintf(stderr,"ERRO: a lista nao abriu\n"); return 3; }
    int k;
    for(k=1;k<a;k++) tap(DN);              /* cursor ate o slot a */
    IV[L2]=1;                              /* L2 + BAIXO move o MOD, nao o cursor */
    for(k=a;k<b;k++) tap(DN);
    IV[L2]=0; step(5);
    imprime("depois");
    coerencia("depois");
    FILE *f=fopen(arq,"wb"); if(!f) return 2;
    fwrite(PVAR,sizeof(int),128,f); fclose(f); return 0;
  }

  int alvo = atoi(argv[2]);
  const char *arq = argv[3];
  memset(PVAR,0,sizeof(PVAR));            /* Cronus limpo */
  gpc_init(); step(3); Switch_Mode(1); step(30);
  imprime("antes");

  /* abre a lista: R1 + OPTIONS */
  IV[R1]=1; tap(OPT); IV[R1]=0; step(3);
  if(MenuDin!=1){ fprintf(stderr,"ERRO: a lista nao abriu (MenuDin=%d)\n",MenuDin); return 3; }

  /* desce o cursor ate o slot alvo */
  int k;
  for(k=1;k<alvo;k++) tap(DN);
  if(MenuCursor!=alvo-1){ fprintf(stderr,"ERRO: cursor em %d, esperado %d\n",MenuCursor,alvo-1); return 3; }

  /* segura TRIANGLE ate o DELETAR? */
  IV[TRI]=1;
  for(k=0;k<300 && MenuDin!=38;k++) step(1);
  IV[TRI]=0; step(2);
  if(MenuDin!=38){ fprintf(stderr,"ERRO: o DELETAR? nao apareceu\n"); return 3; }

  /* confirma com X */
  tap(X); step(40);
  if(MenuDin!=1){ fprintf(stderr,"AVISO: MenuDin=%d apos o X\n",MenuDin); }
  imprime("depois");
  coerencia("depois");
  FILE *f=fopen(arq,"wb");
  if(!f){ fprintf(stderr,"nao gravou %s\n",arq); return 2; }
  fwrite(PVAR,sizeof(int),128,f); fclose(f);
  return 0;
}
