<img src="mascote.png" alt="A mascote do D-Sig: uma vespa-marinha" width="150" align="right">

# D-Sig RAM

**Roteador de sinais para Cronus Zen, sem memória persistente.** Um script GPC que recebe
uma entrada do controle e a encaminha para até duas saídas — quatro passos, no TURBO —,
com condição, gatilho, tempo
e relação entre MODs — mais um aplicativo web que cataloga as configurações, explica o que
cada uma vai fazer e gera o script pronto para o Zen Studio.

Aqui **o app é a única fonte de verdade.** O que você monta nele vira o script; o que você
ajusta no aparelho vale até desligar.

👉 **[cdanv.github.io/D-Sig-RAM](https://cdanv.github.io/D-Sig-RAM/)** — o aplicativo

---

## O que este projeto é, e o que ele não é

O **D-Sig** original guarda a configuração na EEPROM do Cronus: o que você ajusta no
aparelho sobrevive ao desligamento, e para isso existem uma permutação, um selo de
configuração, uma migração de layout e um caminho de gravação. Essa linha continua
existindo e é outro repositório.

O **D-Sig RAM** tirou tudo isso. Nada persiste. A configuração entra pelo script, em todo
boot, e vive em RAM enquanto o Cronus estiver ligado.

| | D-Sig | D-Sig RAM |
|---|---|---|
| ajuste no aparelho | sobrevive ao desligamento | vale até desligar |
| o que manda | a EEPROM, com o app como padrão | **só o app** |
| gravar na EEPROM | `SHARE` 1 s | não existe |
| desgaste da EEPROM | real, e limitado | **zero** |
| teto de MODs | 20, imposto pela EEPROM | de tamanho de script |

**Por que alguém iria querer isso:** a EEPROM do Cronus é descrita na documentação como
boa para *milhares* de ciclos de gravação, e o preço de administrá-la era alto — a
permutação, o selo e a migração existiam só para que o aparelho e o app não discordassem.
Sem ela, **uma fonte de verdade só**, nenhum desgaste, boot mais simples, e o teto de MODs
deixa de ser uma lei da memória para virar uma escolha.

**O preço, sem letra miúda:** o que você mexer no OLED se perde ao desligar. Para valer de
vez, muda no app e gera o script de novo. É a troca inteira, e ela é deliberada.

## O que você precisa

| | |
|---|---|
| **Cronus Zen** | com um DualSense (PS5). O script é escrito para esse par |
| **Zen Studio** | para compilar e gravar o script |
| **Um navegador** | o app é uma página só, funciona offline depois de aberta |

O app é um **PWA**: abra o link, use o "Adicionar à tela de início" do navegador e ele
passa a abrir como aplicativo, sem barra de endereço e sem internet.

## Começando

**1. Monte a configuração no app.** Crie um jogo, dê nome aos quatro domínios, e adicione
MODs. Cada MOD tem cinco seções:

| seção | o que define | exemplo |
|---|---|---|
| **ALFA** | a **fonte**: qual entrada o MOD observa | o analógico esquerdo |
| **BETA** | a **condição**: a partir de que valor ele conta como acionado — e, sem ALFA, a **intensidade** da resposta | acima de 20%; ou travar em 50% |
| **GAMA** | o **gatilho**: o que liga e desliga o MOD | dois cliques no CROSS |
| **DELTA** | a **saída**: para onde o sinal vai, e com que tempo | TURBO no CROSS, 150 ms |
| **ZETA** | a **relação** com os outros MODs | exclui o MOD_04, bloqueia o MOD_07 |

MOD parecido com outro não precisa ser refeito: **Copiar este MOD**, no fim da tela do
MOD, e depois **Colar MOD copiado**, na tela do jogo — do mesmo jogo ou de outro. A cópia
entra na primeira vaga da lista e abre para editar.

O app mostra, em português, o que a combinação vai fazer — e **avisa** quando as
configurações se atrapalham: dois MODs escrevendo no mesmo destino, alvo de ZETA que não
divide domínio com quem o aponta, cadeia de ASSOC fechada em círculo, gatilho que o
PASSIVO engole.

**2. Gere e grave.** "Gerar código" entrega o `.gpc` inteiro. Abra no Zen Studio, Build,
grave num dos slots.

**3. Ajuste no aparelho, para experimentar.** **R1 + OPTIONS** abre o menu no OLED. Dali se
cria, edita, reordena e apaga MOD sem computador — `UP`/`DOWN` navega, `LEFT`/`RIGHT`
ajusta, `X` confirma. A lista completa de comandos está dentro do próprio app, na ajuda.

O **R** ao lado de um MOD na lista significa "mexido no aparelho, diferente do que o app
gerou" — e, como nada persiste, isso é o mesmo que **vai se perder ao desligar**. É o aviso
para levar a mudança de volta ao app.

## Os quatro domínios

Cada script tem quatro **domínios** — conjuntos de MODs que ligam juntos. Um MOD pode
pertencer a vários ou a nenhum, e só um domínio fica ligado por vez:

| | |
|---|---|
| **L1** + duplo-clique no **L3** | D1 |
| **R1** + duplo-clique no **R3** | D2 |
| **L1** + segurar o **L3** | D3 |
| **R1** + segurar o **R3** | D4 |

O L1 (ou o R1) tem de estar pressionado durante a ação no analógico — é o comando que mais
se esquece. O mesmo comando, no domínio que já está ligado, desliga. O LED do Cronus muda
de cor e o OLED mostra o nome que você deu ao domínio.

Serve para separar contextos do mesmo jogo: a pé e no veículo, mira e movimentação,
combate e exploração.

## Limites, sem letra miúda

| | |
|---|---|
| MODs por script | **30** |
| Saídas por MOD | **2** no DIRECT e no STATIC; **4 passos** no TURBO |
| Domínios | **4** |
| Nome do jogo no OLED | 34 caracteres (17 por linha, quebrados na palavra) |
| Nome de domínio no OLED | 9 caracteres |

São **30** MODs por script. A parede dura é 31, e ela não é escolha: as máscaras de
estado guardam um bit por MOD num inteiro de 32, e o bit 31 é o do sinal — uma máscara
negativa envenena todo deslocamento e toda comparação do script. Sobram os bits 0 a 30.

**Para em 30 por dois motivos.** O primeiro é tamanho (a tabela abaixo). O segundo é o bit
30: parando em 30, ele não pertence a MOD nenhum, e a máscara fica a dois bits do sinal em
vez de um — o dia em que alguém errar um deslocamento, erra num bit que não carrega
configuração.

Memória nunca foi o gargalo: o script usa **627 das 1.024** variáveis do Cronus com 30
MODs, contra 487 com 20. Esse número não é estimativa — a mesma contagem aplicada à linha
antiga dá **481**, e é exatamente o `Variable slots 481/1024` que o Zen Studio informou na
auditoria da 1.0.16. O gargalo é **tamanho de código**:

Cada MOD a mais custa cerca de **3.000 bytes de fonte**.

**Quanto isso dá compilado depende do modelo, e há dois.** O compilador do Zen Studio
mediu a linha antiga em duas configurações na mesma sessão (auditoria da D-Sig 1.0.16):
o avulso, 188.096 B de fonte → **52.032** compilados; e o extremo de 20 MODs, 195.339 B →
**53.216**. Dois pontos dão uma reta:

> compilado ≈ **21.284 + 0,1635 × fonte**

Ou seja, há cerca de **21 KB de parte fixa** — e por isso a razão simples 0,2724, que é
esses mesmos 53.216 divididos pela fonte, **superestima** quando se extrapola para cima:
ela erra 789 bytes para baixo já no outro ponto medido.

| | fonte | pela reta | pela razão 0,2724 |
|---|---:|---:|---:|
| 20 MODs (1.0.6) | 183.444 B | ~51.272 B (78,2%) | ~49.975 B (76,3%) |
| 30 MODs (1.0.7) | 213.372 B | ~56.164 B (85,7%) | ~58.129 B (88,7%) |
| 30 MODs (1.0.9) | 211.314 B | **~55.827 B (85,2%)** | ~57.562 B (87,8%) |
| pior caso, 30 MODs | 214.140 B | **~56.289 B (85,9%)** | ~58.332 B (89,0%) |

⚠️ **A faixa honesta é 86% a 90%, e nenhum dos dois modelos é medição.** Os dois foram
ajustados na **outra linha** do projeto e extrapolam ~18 KB além do maior ponto medido. E
a reta tem um defeito próprio: a inclinação de 0,1635 foi medida sobre código de
`Config_Inicial` (chamadas `Set_`), enquanto o que cresce aqui são árvores de despacho —
outro tipo de código. **O número do Build é o que decide.**

O que os dois modelos concordam é que **cabe**: a dúvida é de quanta folga sobra para o
próximo recurso, não de viabilidade. Parar em 30 em vez de 31 devolveu menos de **um ponto
percentual** — guarda uma cota de MOD, não resolve a questão.

O Cronus guarda **256 KB** de script no total: com 56 a 59 KB cabem **4** D-Sig RAM de 30
MODs, contra 5 de 20 MODs. Mais MODs e mais slots são objetivos que se contrariam, e a
conta acima é a que decide entre eles.

**O que não sobrevive ao desligamento:** tudo. É o ponto do projeto.

## Estado

**Versão 1.0.31.** **O `PASSIVO` deixou de ser um interruptor só.**

Um MOD em **PASSIVO** cala do jogo a fonte que escuta **e os botões dos seus gatilhos**.
Isso é o que quase sempre se quer — e era um interruptor para o MOD inteiro, num MOD que
pode ter **quatro gatilhos e um BLOK**. Quem queria calar um botão calava os cinco.

Agora cada entrada do GAMA tem o seu próprio **· sinal cru**, `ATIVO` ou `PASSIVO`, abaixo
do botão a que pertence. `PASSIVO` é o de sempre; `ATIVO` é a exceção: **aquele botão chega
ao jogo, apesar do PASSIVO do MOD**, e os outros continuam calados.

**Quem pediu foram quatro MODs da biblioteca, contados e não estimados.** Dos 30 MODs em
PASSIVO, 26 calam uma entrada só e estão certos. Os outros quatro levam carona: um deles
cala o **TRIANGLE**, que é o gatilho de outro MOD do mesmo domínio; outro cala o **CIRCLE**,
que é o ALFA do MOD vizinho. Não existe, na biblioteca inteira, um MOD que queira calar
uma entrada que ele não toca — então o campo contém **só as entradas que o MOD já toca**.

**Não custou variável nenhuma.** Os cinco bits moram no 10 ao 14 de uma palavra que já
existe (a mesma que guarda o VE e o MODO do BLOK) e que o app reenvia a cada boot. A
alternativa medida — 30 variáveis novas e duas árvores de despacho — custaria **1.088
bytes** num script que já está perto do teto do Zen Studio. O que este custou foi medido
no compilador: **+80 bytes**, e nenhum slot de variável nem de pilha. O pior caso de 30
MODs fechou em **60.832 bytes — 92,85%**, com 0 erros e 0 avisos.

**E nada do que já está gravado mudou.** O bit **ligado** é a exceção, não o silêncio: a
palavra nasce em zero, logo todo MOD existente continua exatamente como era. Os dois hashes
de comportamento do `embutir.py` ficaram **inalterados desde a 1.0.30**.

**Medido, não afirmado.** Doze cenas novas no banco de supressão, cinco delas controles. A
mais forte é uma igualdade: com as três exceções ligadas, a saída é **byte a byte igual** à
do mesmo MOD em `ATIVO`. E o avesso também: com o MOD em `ATIVO`, os bits ficam inertes.
O portão de publicação ganhou a verificação de número **39**, com controle interno — mesmo
MOD, um gatilho calado e o outro passando —, e no app são 24 afirmações e **nove
sabotagens**.

**O que ficou de fora, de propósito:** a supressão não ganhou condições. O gatilho precisa
ficar calado **sempre**, senão o próprio toque que liga o MOD vazaria para o jogo — e em 24
dos 30 MODs é o gatilho que liga o MOD. A exceção é estática pelo mesmo motivo que o
PASSIVO é.

### 1.0.30 — o resumo e a auditoria voltaram a dizer `PASSIVO`

O campo **MODO** do ALFA tem duas palavras, `ATIVO` e `PASSIVO`, e elas aparecem no app, no
OLED e no `MANUAL.md`. Só que o **resumo** de cada MOD e a **auditoria** vinham dizendo uma
terceira: `VIRT`.

`VIRT` foi a palavra da **1.0.1**, que trocou `ATIVO/PASSIVO` por `FISC/VIRT`. A **1.0.2**
desfez a troca e a **1.0.4** registrou que estava desfeita. O campo voltou, o OLED voltou, o
manual voltou — o resumo e a auditoria ficaram atrás, por **29 versões**. Numa ferramenta
usada com o celular numa mão e o controle na outra, isso é defeito, não detalhe.

**Por que o portão não pegou.** A regra que compara os rótulos do app com os do script
compara as **listas**: `MODOP` contra `F1_ATIVO`/`F1_PASSIV`. A lista estava certa desde a
1.0.2. A divergência morava na **prosa**, que nenhuma regra lia. Agora lê: `VIRT` só pode
aparecer em linha de comentário, onde é história e não promessa. A checagem foi vista
reprovar a 1.0.29 nas três linhas erradas antes de valer.

A linha **D-Sig** antiga não tem o defeito — lá a troca da 1.0.1 nunca aconteceu, e por isso
a checagem nova fica só nesta linha: do outro lado ela não poderia reprovar nada.

### 1.0.29 — o OLED mostra o nome que você deu ao MOD

A tela do Cronus dizia `MOD_01`, `MOD_02`, `MOD_03` — e quem tem dez MODs configurados não
sabe qual é qual com o controle na mão. Agora cada MOD tem um campo **Nome no aparelho**, de
até **7 caracteres**, e é ele que o OLED escreve: no cabeçalho de cada tela do MOD, na lista
de MODs, e na lista do ZETA.

**Não custou um byte no Cronus.** Os trinta `const string` dos rótulos já existiam e já eram
impressos; o app passou a escrever neles, pela mesma estrada que já levava o nome do jogo e
os quatro nomes de domínio. O script não ganhou uma linha de código — só texto diferente.

**Os 7 são medidos.** O rótulo é impresso em quatro posições, e manda a mais apertada: o
cabeçalho do wizard, em `x=78`, onde sete caracteres a 7 px terminam em **127** dos 128 px
da tela. O oitavo sairia. E o `MOD_01` de sempre já ocupava 6 dos 7.

| onde | `x` | cabem |
|---|---:|---:|
| **cabeçalho do MOD** | **78** | **7** |
| cabeçalho, variantes | 72 · 70 | 8 |
| lista do ZETA | 30 | 14 |
| lista de MODs | 5 | 13 |

O número não é escolhido nem copiado: o portão **lê os `x` do script** e reprova se o teto
do app não couber no mais apertado deles — e reprova nas duas direções, subir o teto ou mover
a coluna.

Vazio, o OLED continua em `MOD_nn`. Acento vira a letra sem acento e aspas saem, pela mesma
regra do nome do jogo. E a **Nota** continua livre e longa, só no app.

### 1.0.24 — o app avisa do gesto fantasma

**O app avisa do gesto fantasma.**

Suspender um MOD **derruba o destino dele, e devolvê-lo o levanta**. Se esse destino é um
botão, e outro MOD lê esse botão com **FISC+DLT**, chega lá uma soltura e depois um
aperto — **um gesto inteiro que ninguém fez**.

Isto não é novo e não é defeito: cada peça faz o que deve. É a soma que surpreende, e foi
ela que encerrava um acelerador travado no meio de uma curva. Agora está medida (cenas C1 a
C5 do banco de ZETA) e **o app avisa**:

> **Gesto fantasma:** AFTER no **R1**: o MOD_09 escreve nesse botão e pode ser suspenso
> (ZETA BLOQ). Suspender um MOD *derruba o destino dele, e devolvê-lo o levanta* — com
> FISC+DLT isso chega aqui como uma soltura e depois um aperto, *sem ninguém tocar no
> botão*.

O aviso aparece na auditoria do MOD, e **só** quando o outro MOD pode ser **suspenso** —
ZETA BLOQ ou GAMA BLOK em `BLOQUEIO`. O EXCL e o BLOK em `FINALIZA` **desligam e não
devolvem**: não produzem o par de bordas, e acender o mesmo aviso neles transformaria o
aviso em ruído.

Qual metade do gesto machuca depende do gatilho:

| reagem à **soltura** | reagem ao **aperto** |
|---|---|
| AFTER, HOLD `ATÉ` | 2CLK, TOGGLE, HOLD `APÓS`, BLOK |

Querendo ler só o dedo, troque o gatilho para `FISC`.

### 1.0.23 — o GAMA BLOK ganhou MODO e VE

**O GAMA BLOK agora bloqueia *ou* finaliza, e pode enxergar o DELTA.**

O BLOK sabia uma coisa só: enquanto você segurava o botão, a resposta do MOD ficava
suspensa; ao soltar, ela voltava. Era útil e era pouco — e o botão do BLOK era o único
GAMA que **não** contava o que outro MOD escrevesse ali. Os outros quatro gatilhos
ganharam essa opção na 1.0.23; o BLOK ficou de fora sem motivo que se sustentasse.

Agora a tela do BLOK tem os mesmos três campos dos outros:

| campo | valores | o que significa |
|---|---|---|
| botão | qualquer um | o botão do BLOK, como antes |
| **MODO** | BLOQUEIO · FINALIZA | suspender enquanto segurado, **ou** desligar o MOD |
| **VE** | FISC · FISC+DLT | só o botão físico, **ou** também o que um DELTA escreve nele |

BLOQUEIO e FISC são o padrão e são o comportamento de sempre: **um BLOK já configurado
não muda em nada.**

**MODO FINALIZA** faz do BLOK um finalizador de verdade — aperta, o MOD desliga, e soltar
**não** o traz de volta. Dispara uma vez por aperto, como o FINALIZA. A diferença entre os
dois está em quem pode religar: o GAMA FINALIZA tem a opção **ALTERNA**, que liga e
desliga no mesmo botão; o BLOK só desliga. Quem quer alternar usa o FINALIZA, que já faz
isso — a mesma função em dois lugares da tela é o que este projeto evita.

**VE FISC+DLT** vale nos dois modos, e é o que faltava para encadear MODs: um MOD que
escreve **R1** pelo DELTA agora **suspende** — ou **desliga** — outro cujo BLOK está no
**R1**, sem ninguém tocar no botão. As três regras dos outros gatilhos continuam valendo:
o botão tem de ser um destino possível, **TOUCH** e **SHARE** não são, e **o MOD nunca
enxerga o próprio DELTA**.

Nada disso ocupou bit novo no MOD. Os dois campos moram na mesma palavra que já levava o
modo e o VE dos outros quatro gatilhos, nos bits 8 e 9, que estavam vazios — e o bit 8 não
foi escolhido: é exatamente onde a sequência dos outros quatro VE continua. É configuração
de **RAM**, como o próprio BLOK sempre foi: vive até o Cronus desligar e o app a reaplica.

### 1.0.22 — a regra dos dois menus, cumprida

**Com o menu de configuração aberto, nada mais chega ao jogo.**

São dois menus no Cronus, e eles sempre tiveram propósitos diferentes:

| | o que faz |
|---|---|
| **OPTIONS** sozinho — o painel | **congela os MODs**, e o controle fica **normal** |
| **R1 + OPTIONS** — o editor | **suprime tudo**: nada chega ao jogo |

O primeiro já era assim. O segundo **só suprimia os catorze botões** de navegação — e os
dois analógicos, o touchpad, o `SHARE` e o `PS` continuavam chegando ao jogo. Na prática:
editar um MOD com o polegar encostado no analógico **mexia a câmera**, e o dedo apoiado no
touchpad voltava a desviá-la.

Agora o editor suprime as 25 entradas. O painel continua sem suprimir nenhuma, que é a
razão de ele existir: o aparelho para de intervir e o jogo responde como responderia sem o
Zen.

### 1.0.21 — a tela CONFIRMAR avisa que o ajuste vive até desligar

Configurar um MOD pelo próprio aparelho sempre funcionou, e continua. O que faltava era a
tela dizer o que acontece depois: nesta linha **não há EEPROM**, então o ajuste feito no
OLED vale **até o Cronus desligar**. A tela CONFIRMAR era igual à da linha antiga, onde
"confirmar" gravava de verdade — e nada avisava da diferença.

Agora ela diz, nas duas linhas que cabem nos 128 pixels do visor:

```
VALE ATE DESLIGAR
GUARDE NO APP
```

O menu do aparelho continua inteiro, e é ótimo para **experimentar** — mexer no DELAY, no
limiar, no gatilho, e sentir o resultado na hora. O que você quiser manter, guarde no app:
é ele que gera o script.

### 1.0.20 — o app se oferece para atualizar sozinho, mesmo sem ser fechado

O aviso de versão nova já existia, mas só aparecia **na carga** — e um app instalado fica
aberto dias, num tablet semanas. Quem não fechava o app nunca via versão nova. Agora ele
pergunta também **ao voltar** para o app e, se ficar aberto, **de hora em hora**.

Nada atualiza por si: perguntar ao servidor não troca nada. Quando houver versão nova
aparece a barra de sempre, e **atualizar continua sendo o seu toque**.

### 1.0.19 — a biblioteca viaja sozinha entre os seus aparelhos

Editar no celular e depois reeditar tudo no PC acabou. O app guarda uma cópia da sua
biblioteca num **gist privado** da sua conta do GitHub, e a mantém em dia nos dois lados:
cada edição sobe sozinha alguns segundos depois, e o app puxa o que houver de novo quando
você o abre ou volta para ele.

**No primeiro aparelho** você cria um token clássico no GitHub marcando **só o escopo
`gist`**, cola em `Exportar / importar` e toca em **Criar o gist**. **Nos outros** você não
repete isso: copia a **chave do aparelho** e cola. O token fica **só naquele navegador** —
não vai para o repositório, não aparece no `Exportar / importar`, e com o escopo `gist` não
alcança mais nada da sua conta.

**Se os dois lados mudarem** desde a última sincronização, o app **pergunta** qual manter e
não funde nada: fundir sem saber qual jogo é "o mesmo jogo" perderia edição em silêncio.

**Não usei Telegram** nem bot nenhum, e a razão é concreta: um bot só fala com a API dele
usando o **token do bot**, que num app estático fica legível no código-fonte — e quem o
tiver lê e escreve a sua biblioteca inteira. Aqui o token é **seu**, no **seu** aparelho.

Continue exportando de vez em quando: esta cópia vive na sua conta do GitHub, e conta do
GitHub também se perde.

### 1.0.18 — o SINAL vale com fonte de botão

Um `CROSS` como ALFA travando o `LY` só conseguia travar **para a frente**. O campo que
escolhe o sentido existia, estava gravado no MOD, e o motor o jogava fora em silêncio na
borda do travamento. Agora ele vale.

E o BETA com fonte de botão passa a **mostrar o que serve e dizer o que não serve**: o
`SINAL` aparece (só no DELTA STATIC com destino de eixo, que é onde ele faz diferença), o
`MULT` continua escondido — um botão não tem intensidade, o STATIC trava sempre em 100% —
e a tela agora **explica por quê**, em vez de deixar a seção vazia.

Nada muda em nenhum MOD existente: todos estão gravados com o sentido positivo, que é o
que o motor já fazia.

### 1.0.17 — a janela do 2º clique é sua

Eram **três números fixos** no script: 250 ms para trocar de domínio, 250 ms para o
duplo-toque do touchpad e 300 ms para o gatilho 2CLK de um MOD. **A mão é a mesma nos
três** — agora é um número só, e você escolhe:

**200 · 250 · 300 · 400 · 500 · 650 · 800 ms**

O campo está na tela do jogo, junto dos nomes dos domínios, porque é **do jogo** e não de
um MOD: descreve a sua mão, não a função. O padrão é **300 ms**, que é a janela que o 2CLK
sempre teve.

E a janela agora vale o que diz. Medido antes: uma janela de 300 aceitava o segundo clique
só até **290**, e a dos domínios, que dizia 250, aceitava até **240** — o quadro em que a
janela *abre* consumia um pedaço dela. Os sete valores foram medidos um por um, e cada um
aceita exatamente o seu número e recusa o número mais 10.

**O que muda no que você já tem:** trocar de domínio e o duplo-toque do touchpad ganharam
janela maior — de 240 ms efetivos para 300. Quem achava o duplo clique do domínio apertado
tem 60 ms a mais sem mexer em nada. **Se quiser o aperto de antes, escolha 250.**

**Pelo OLED não se edita** — só pelo app, como já é com a opção VE dos gatilhos. Uma tela
nova no aparelho é uma decisão separada.

### 1.0.16 — o DELAY vence na hora

O único erro de tempo do projeto saiu. Um DELAY de 300 ms vencia aos **290**; de 700, aos
690; de 1200, aos 1190. Agora os três batem com a tabela:

| DELAY | antes | agora |
|---|---|---|
| 300 ms | 290 ms | **300 ms** |
| 700 ms | 690 ms | **700 ms** |
| 1200 ms | 1190 ms | **1200 ms** |

Vale com ALFA e sem ALFA, nas duas linhas. Com isso **todos** os tempos configuráveis do
D-Sig medem exatamente o que a tela diz — eram 40 e poucos valores certos e um errado.

**O que muda para você:** cada MOD com DELAY responde 10 ms mais tarde do que respondia.
É o tempo que faltava, não um atraso novo.

### 1.0.15 — o `THR_IN` não é mais oferecido em 0

O app oferecia o valor e escrevia "sem condição"; o aparelho entendia **"nunca responde"**.
Com limiar zero a zona da fonte fica ativa desde o boot, e as respostas só são religadas na
**borda de entrada** na zona — sem borda, nunca voltam. O MOD calava.

Agora a lista do `THR_IN` começa em **5**, nos dois lugares em que ela aparece no app e no
menu do aparelho. O `THR_OUT` continua aceitando 0, que ali significa "sem teto" e funciona.

**Nada do que você tem muda:** nenhum dos MODs da sua biblioteca usa o valor, e um MOD
antigo gravado com 0 **se conserta sozinho** — ao carregar o jogo no app e ao abrir o MOD no
aparelho. O campo continua de 0 a 20 no registro; o que saiu foi a oferta.

### 1.0.14 — o AUTO-FIM do STATIC renova

Uma chamada nova dentro da janela de encerramento **renova o tempo**, em vez de ser
ignorada. Antes, um STATIC com AUTO-FIM de 500 ms caía aos 500 mesmo que você acionasse a
fonte de novo aos 300:

| | antes | agora |
|---|---|---|
| um toque só | cai aos 500 | cai aos 500 |
| 2º toque aos 300 | cai aos 500 | **cai aos 800** |
| 2º e 3º, aos 300 e 600 | cai aos 500 | **cai aos 1100** |

E **sem ALFA**, com o GAMA como fonte, o 2º acionamento **renova** em vez de desligar o MOD
no meio da janela — *"o auto encerramento do STATIC coloca a fonte ALFA ou GAMA praticamente
só para ativar"*. O TURBO por ciclos já fazia isso desde a 1.0.21; agora os dois
auto-finalizadores do D-Sig seguem a mesma regra.

O que **não** mudou, e é a outra metade da regra: um GAMA marcado **FINALIZA** continua
interrompendo dentro da janela, e o **BLOK** continua *suspendendo sem interromper* — ele
congela o relógio e a janela termina depois, descontado o tempo suspenso.

**Nenhum dos 140 MODs da biblioteca usa STATIC com AUTO-FIM**, então nada muda no que você
já tem. É correção do modelo, não de sintoma.

### 1.0.13 — um GAMA em ALTERNA voltou a ser chave

Num MOD que tem ALFA, a opção **ALTERNA / FINALIZA** do GAMA não significava nada: os dois
modos faziam a mesma coisa, e nenhum dos dois conseguia manter o MOD desligado. Medido
antes, com o ALFA no `CIRCLE` e o TOGGLE no `TRIANGLE`, tocando o `TRIANGLE` com o `CIRCLE`
solto — onde só uma chave pode mudar algo:

| | o que o `SQUARE` fez |
|---|---|
| **ALTERNA**, antes | respondeu ao `CIRCLE` **as três vezes** — o `TRIANGLE` não fez nada |
| **ALTERNA**, agora | respondeu, o `TRIANGLE` **desligou a chave**, a 2ª vez não respondeu, o `TRIANGLE` religou |
| **FINALIZA** | responde sempre, e só derruba resposta **de pé** — como deve |

E com o ALFA **segurado**, que é onde o FINALIZA age, a diferença fica nítida: os dois
cortam, mas o FINALIZA deixa o ALFA religar e o ALTERNA não.

```
ALTERNA   corta aos 100 ms e MANTEM                (só o gatilho a levanta)
FINALIZA  corta aos 100 ms e o ALFA religa aos 270
```

Vale para os quatro gestos — 2CLK, TOGGLE, HOLD e AFTER.

É a regra do Daniel: *"quando ALFA e GAMA estão no mesmo MOD, GAMA vira uma chave de
ativação/desativação do ALFA no modo alterna, ou só finaliza no modo finalizar."*

**Nada a reconfigurar.** Um MOD com ALFA **nasce ligado**, inclusive a cada troca de
domínio, então ele continua funcionando sem que você precise armar nada; a chave serve para
desligá-lo quando você quiser. Na biblioteca é **1 MOD em 140** que passa a fazer o que
pedia: *GPs e Rally* MOD 06, "Freio de mão Rally", cujo duplo-clique no `R3` não fazia nada.

### 1.0.12 — um GAMA marcado FINALIZA voltou a finalizar

Num MOD que tem ALFA, marcar um gatilho como **FINALIZA** não fazia absolutamente nada.
Os quatro — 2CLK, TOGGLE, HOLD e AFTER — ficavam inertes: o botão era lido, o gesto era
reconhecido, e a resposta continuava de pé como se nada tivesse acontecido. Medido antes de
mexer, com o ALFA no `CIRCLE` e o gatilho no `TRIANGLE`:

| gatilho | em ALTERNA | marcado FINALIZA |
|---|---|---|
| 2CLK | corta em 130 ms | **não corta** |
| TOGGLE | corta em 100 ms | **não corta** |
| HOLD | corta em 150 ms | **não corta** |
| AFTER | corta em 170 ms | **não corta** |

Na biblioteca do Daniel era **1 MOD em 140**: o *Mad Max* MOD 08, "Ajuste vertical da
mira" — `LY` PASSIVO com TOGGLE no `L1` em FINALIZA, que nunca finalizou. Agora corta, e
quem devolve a resposta é a próxima entrada do ALFA, como sempre foi a regra.

Quem não usa FINALIZA não vê diferença nenhuma: nada mais mudou de comportamento.

### 1.0.11 — um GAMA em `L2` ou `R2` passou a obedecer ao THR_IN e ao THR_OUT

Antes, um MOD sem ALFA com o GAMA num gatilho analógico ligava com **qualquer** toque. Um
`THR_IN` escrito no MOD ficava gravado e ignorado: o gatilho usa `event_press`, que é
*"valor diferente de zero"*, e um toque de **1%** no L2 já ligava o MOD. Para uma mão que
treme, isso é um disparo falso a cada roçar.

Agora o gatilho analógico **é** a fonte, e obedece ao BETA como um ALFA em `L2`/`R2` sempre
obedeceu — fora da zona ele não vê nada: nem nível, nem borda. É a regra do Daniel: ALFA e
GAMA são a mesma coisa, e só deixam de ser a mesma coisa quando atuam juntas. Havendo ALFA,
nada muda: o BETA é do ALFA e o gatilho apenas finaliza.

O painel **BETA do app passou a aparecer** nesse caso, com `MULT`, `SINAL`, `THR_IN` e
`THR_OUT` — antes ele mostrava só os dois primeiros, porque olhava a fonte e não o MOD. O
menu do aparelho ganhou as mesmas quatro linhas.

E a regra da zona virou **uma função só** (`Zona_Thr`), usada pela fonte e pelos gatilhos.
Antes existia em um lugar; agora que são dois usos, não há como divergirem. Com isso saíram
duas variáveis que só serviam para guardar o limiar durante a comparação.

**Nenhum MOD existente muda de comportamento na prática:** os 6 MODs da biblioteca com GAMA
em `L2`/`R2` e sem ALFA têm `THR_IN` em **5**, e um toque de verdade passa de 5 no primeiro
quadro. O que muda é que agora o número pode ser levantado.

**Versão 1.0.10.** **Os eixos do touchpad passaram a ser eixos.**

`TOUCH_X` e `TOUCH_Y` tinham uma categoria própria no BETA que oferecia **só o MULT**, e o
aparelho escrevia `SOMENTE_MULT` na tela. Agora eles têm as mesmas condições de `LX`, `LY`,
`RX` e `RY`: MULT, THR_IN, THR_OUT e **DIR**.

A tela prometia menos do que o motor já fazia. Medido antes de mexer, o `THR_IN` **sempre**
funcionou no touch — ele cai no mesmo caminho dos eixos, não no dos botões. O único campo
que de fato faltava era o `DIR`, que decide se o MOD responde ao lado negativo, ao positivo
ou aos dois. Num touchpad, que é bipolar como um analógico, isso é a diferença entre
"deslizar para a esquerda" e "deslizar".

Com a categoria extra fora, saíram do script um `define`, um ramo do menu, uma tela de OLED
inteira e uma `const string`. **Nenhum MOD existente muda de comportamento** — nenhum dos
140 da biblioteca usava `TOUCH` como fonte. O que muda é o que o app passa a oferecer.

**Versão 1.0.9.** **Todo tempo, no app e no Cronus, agora é escrito em milissegundos** —
e o aparelho deixou de ter uma segunda cópia desses números.

Eram seis notações convivendo: `30ms`, `1.0s`, `0.25s`, `2.0s`, `OFF`, `---`. Agora é uma
só: `1000ms`, `250ms`, `4000ms`, com `---` para desligado.

A parte que importa não é o texto. **Sumiram 44 `const string` e quatro escadas de
`print`** do script — `TRBT_0..7`, `LATT_0..15`, `AFIM_0..11`, `AFT_0..7`. Cada uma era
uma *segunda cópia* de um número que já existia na função `*_Ms` correspondente, e o
comentário que ficava em cima delas registrava o defeito: *"foi esquecer isso que fez a
tela mentir na v3zc"*. O portão compara a tabela do **app** com a função do **script**; a
string do OLED não entrava nessa comparação e podia divergir das duas em silêncio.

Agora a tela imprime o próprio retorno da função, por `Print_Num_Ms`. **O número que a
tela mostra é o número que o motor usa** — não há o que divergir. O script encolheu
**3.454 bytes** e perdeu 4 funções com isso: 211.314 B contra 214.768 B da 1.0.8.

E o portão ganhou uma verificação de **notação**: toda entrada das seis tabelas de tempo
tem de casar com `^\d+ms$`, `---` ou `OFF`. Quatro sabotagens provaram que ela morde.

**Versão 1.0.8.** O **AUTO-FIM do STATIC ganhou tabela de tempo própria**, de `50ms` a
`4000ms`.

Até a 1.0.7 ele reusava a tabela da Latência do TURBO, que vai de 10 a 750 ms. Isso fazia
sentido para economizar — os dois campos moram nos **mesmos bits** (SPVAR_C 18-21) — mas
não fazia sentido para quem usa: a Latência mede o intervalo *entre disparos* de um TURBO,
e o AUTO-FIM mede *quanto tempo um destino fica travado*. São ordens de grandeza
diferentes, e um teto de 750 ms fazia do AUTO-FIM um pulso, não um prazo.

Os bits continuam os mesmos e **nenhum bit novo foi gasto**. O que é próprio de cada tipo
é a leitura, e ela já era por tipo desde que o recurso nasceu. A nova tabela:

`---` · `50ms` · `100ms` · `250ms` · `500ms` · `1000ms` · `1500ms` · `2000ms` · `2500ms` · `3000ms` · `3500ms` · `4000ms`

**E não migrou nada**, porque nenhum MOD da biblioteca usava o campo — os 11 STATIC
estavam todos em `---`. Sobram 4 dos 16 valores que os bits comportam; eles são de graça
**enquanto ninguém usar o campo**, porque mexer na tabela depois reinterpreta o que já
está gravado.

**Versão 1.0.7.** O teto subiu de **20 para 30 MODs.**

A parede dura é 31 — a largura da máscara. Para em 30 por tamanho de código e para deixar
o bit 30 fora da conta; ver [Limites](#limites-sem-letra-miúda) acima, que traz os números
e o aviso sobre a margem.

**Nenhuma linha do caminho dos MODs 1 a 20 foi mexida.** Cada uma das 28 árvores de
despacho ganhou um ramo **por fora** (`if(num > 20) { ...21..30... } else { ...o que já
estava... }`), e o ramo antigo ficou idêntico byte a byte. Isso custa uma comparação a mais
para os MODs antigos e dá quatro para os novos; a alternativa era reescrever 28 árvores que
já passaram pelo aparelho, para ganhar nada. E a prova de que funcionou é direta: os **dois
hashes de comportamento do fuzz ficaram inalterados** — 60.000 voltas no avulso e 60.000 no
configurado, com o mesmo resultado de todas as versões desde a 1.0.0.

**O que não era árvore foi mais perigoso que as árvores.** Dez listas desenroladas
percorrem os slots à mão: seis despachos por máscara (`if(Msk_Run & 524288)`), três listas
de chamadas e a cadeia do `Compact_Pos`. Mais quatro laços com o teto escrito a mão, agora
amarrados ao `MAX_INST`. E três achados que o portão de então não pegaria:

- O `ZETA_NENHUM` valia **21**, que era `MAX_INST + 1` e por isso "um nada que se prova
  pela aritmética". Com 30 MODs o 21 virou slot válido, e as três chamadas-âncora do
  `Config_Zeta` passariam a zerar o ZETA do MOD_21 em vez de retornar na primeira linha.
  Ficou em **32**, e não em 31 (`MAX_INST + 2`), de propósito: 31 é a parede dura, e um dia
  em que o teto suba para lá o 31 repetiria exatamente esta armadilha.
- O `Shift_Mask_Del` limitava a máscara a **20 bits** (`0xFFFFF`). É a mesma falha que o
  comentário dele já registra de uma vez anterior, quando o limite era 15 bits e truncava
  referências aos MODs 16-21 a cada deleção — uma largura adiante.
- As três máscaras de "todas as instâncias travadas" do `Reset_Perfil` também tinham 20
  bits. Os MODs 21-30 nasceriam destravados na troca de perfil, e um TOGGLE no próprio
  L1/R1 da troca dispararia sozinho, que é exatamente o que elas existem para impedir.

**Por isso o portão ganhou a auditoria 3i.** A 3h já contava os degraus das escadas
`param == N`; a 3i cobre as outras três formas de percorrer slots à mão, confere que o bit
de cada despacho é `1 << (k-1)` — um bit errado rodaria o MOD errado e passaria por
qualquer contagem — e exige que o `ZETA_NENHUM` fique fora da faixa de slots. O motivo é o
que a 3h já declarava: o fuzz exercita uma configuração de 17 MODs, então um degrau
faltando no slot 30 não muda comportamento nenhum e o hash passa batido.

**E o portão ganhou uma 29ª verificação, que é a que importa.** Os dois hashes do fuzz
ficarem inalterados prova que os MODs 1 a 20 não mudaram — e confessa que nada no portão
tocava nos slots novos: o molde tem 20 MODs e o fuzz exercita 17. Teste que não consegue
reprovar não prova nada. A verificação nova (`ferramentas/sim/trinta.c`) monta **30 MODs**
pelos próprios `Set_Spvar_*`, com os inteiros saindo do `spvars()` do app, e cobre a
**fronteira** dos dois ramos de cada árvore (o slot 20), o **primeiro** slot novo (21) e o
**último** (30) — este de propósito como órfão adotado por ZETA, para exercitar o bit mais
alto em três máscaras e não só na de execução. São 17 conferências, e **nove sabotagens
foram provadas contra ela**: reverter o `Shift_Mask_Del` aos 20 bits, derrubar o teto de
volta a 20, tirar o slot 30 de cada uma das três máscaras, tirar o 21 da de execução,
quebrar duas folhas de árvore e apagar o rótulo do slot 30. Todas as nove reprovaram.

No app, o `importaSpvars` teve o teto **fixado em 20, de propósito**. Ele lê backup da
linha antiga, cujo slot tem 64 palavras: 60 são 20 MODs, as 61-63 guardam a permutação e a
64 o selo. Com o teto no `NMOD` ele passou a ler a permutação como se fosse o MOD_21 — e
não falhou em silêncio, reprovou. O limite é do formato de origem, não de quantos slots
este app tem hoje.

**Versão 1.0.6.** O **STATIC ganhou um auto-finalizador.**

O STATIC trava o destino e só cai por gatilho finalizador, por outro MOD ou pelo teto do
THR_OUT. Agora ele pode ter um **prazo**: vencido, solta-se sozinho. O padrão é `---`
(desligado), e a tabela é a mesma da Latência do TURBO — 16 valores, de 10 a 750 ms. Cada
acionamento novo dentro da janela **renova** o prazo, como os outros tempos do projeto.

**Não custou memória nova, e isso foi medido.** O tempo mora nos bits 18-21 do SPVAR_C,
que são o `LAT` do TURBO: num MOD STATIC esses bits são lixo, porque `Get_Turbo_Lat` só é
lido dentro de `Executar_Turbo_Fonte` e do `Disparo_Unico`, ambos atrás de
`DST_TIPO_TURBO`. O cronômetro mora no `DS_TrbSt_X_nn`, a célula opaca de estado do TURBO,
que fora dele só é tocada por um `Set_TrbSt_X(num, 0)` no `Aplicar_RespOff_Inst` — que é
exatamente o zerar certo ao finalizar. Nenhuma variável nova, nenhuma árvore de despacho
nova: o script está em ~76% do limite de 64 KB por slot, e os 30 MODs vão engordar todas
as árvores em 50%.

**Os bits viraram um campo por tipo**, e isso não era opcional: o app põe `lat: 4` de
padrão em **qualquer** MOD, então os 11 MODs STATIC da biblioteca já chegavam com 4
gravado ali. Sem o guarda, os onze passariam a se soltar sozinhos em 40 ms. É a mesma
armadilha dos destinos fantasma da 1.0.1, e o conserto é o mesmo: quem não é dono do campo
escreve zero.

Na tela do aparelho, o DELTA do STATIC passou a ter **três linhas** — as duas saídas mais
o `AUTO-FIM:` — e por isso rola, pelo mesmo mecanismo da tela do TURBO. Não cabia uma
terceira linha fixa: com `ROW0_Y=16`, `ROW1_Y=36` e `FOOTER_Y=52`, ela começaria em 46 e
invadiria o rodapé. **As saídas continuam sendo duas** nos dois tipos.

**Versão 1.0.4.** O **MODO do ALFA voltou a ser `ATIVO` / `PASSIVO`.**

A 1.0.2 tinha trocado para `FISC` / `VIRT` querendo que o nome dissesse o que o campo
faz. Errou o alvo: nos **dois** casos a fonte é física — é o mesmo botão, o mesmo
manche. O que o campo decide não é a natureza da fonte, é se o **jogo também a recebe**,
junto com os botões de gatilho, ou se o D-Sig a engole. Nenhum nome que descreva a fonte
caberia nisso, e o antigo já estava na cabeça de quem usa. O bit (`SHIFT_FONTE_PASSIVO`),
a posição e o comportamento nunca mudaram em nenhuma das duas voltas — só o rótulo foi e
voltou, e com ele os identificadores no código.

O `FISC` / `FISC+DLT` do **VE** continua: ali a palavra descreve mesmo o que acontece com
o valor, e é outro campo.

**Versão 1.0.3.** Só o app: o motor não mudou.

O D-Sig RAM deixou de **dividir a biblioteca com o D-Sig**. Os dois são servidos do
mesmo domínio (`cdanv.github.io`), e o navegador guarda dados por domínio e não por
pasta — então a mesma chave significava uma biblioteca só, e salvar aqui passava por
cima do que o outro app lia. A chave agora é própria, e na primeira abertura o catálogo
do D-Sig é **copiado** uma vez; o original fica intacto. O `id` do manifest também era
igual nos dois, o que fazia o navegador tratá-los como o mesmo app instalado.

O **fundo do ícone virou `#2a1030`** (roxo profundo), porque o desenho dos dois apps é o
mesmo e o fundo era a única coisa capaz de separá-los na tela inicial. A escolha foi
medida em Lab, não a olho: qualquer fundo escuro mantém as sete cores do efeito acima de
ΔE 88, então o contraste nunca foi a restrição — o critério que decide é a distância do
`#0d1117`, e este é o maior entre os candidatos (ΔE 23,3) sem perder nenhuma franja.

**Versão 1.0.2.** Três mudanças, todas de modelo, nenhuma de layout de bits.

O **DIRECT e o STATIC passaram de quatro saídas para duas.** O TURBO mantém os quatro
passos, que ali são uma sequência. O campo de bits **não encolheu**: segue o pack de
`19⁴` em 17 bits, compartilhado pelos três tipos — estreitá-lo por tipo traria de volta
as duas representações do mesmo campo que a v3zr removeu. O que mudou é o que cada tipo
pode gravar nele, e o Commit zera os passos 3 e 4 fora do TURBO. Medido nos 7 jogos da
biblioteca antes de cortar: dos 44 MODs DIRECT/STATIC em uso, 38 têm uma saída e 6 têm
duas; **nenhum** tem três ou quatro.

O **ATIVO/PASSIVO do ALFA virou FISC/VIRT** — mesmo bit, mesmo comportamento, só o nome.
**Desfeito na 1.0.4** (ver acima): o nome descrevia a fonte, e não é a fonte que muda.

O **VE do GAMA** passou a mostrar `FISC` / `FISC+DLT` em vez de `FISICO` / `+DELTA`. O
`+DELTA` sozinho dizia "só o DELTA" quando o que acontece é o físico **mais** o DELTA.

Da 1.0.0, que derivou da D-Sig 1.0.28: saiu toda a EEPROM — 22 funções, a permutação em
base-21, o selo, a migração de layout e o caminho de gravação —, e entraram as duas
correções da 1.0.28, o campo **VE** na tela do GAMA (existia no app e no motor e não
tinha tela no aparelho) e o **GAMA AFTER** que deixou de finalizar às cegas.

⚠️ **O script ainda não passou pelo compilador do Zen Studio nem pelo aparelho.** Antes de
confiar nele, faça o Build e confira 0 erros e 0 avisos. A última versão validada em
hardware é a **D-Sig 1.0.17**, da outra linha, e nenhuma medição dela vale como prova aqui:
a arquitetura mudou.

Cada publicação passa por um portão de **39 verificações** que executam o script num
simulador. Nenhuma delas foi aceita sem antes ser provada contra uma sabotagem deliberada:
um script quebrado de propósito tem de reprovar nela, senão a verificação não está
verificando nada.

### O que mudou no portão, e por quê

Três verificações da linha antiga não vieram, e vale dizer o motivo — todas as três
passariam **por construção** aqui, e teste que não consegue reprovar não prova nada:

| saiu | por quê |
|---|---|
| o ZETA sobrevive ao desligamento (2 verificações) | nada sobrevive; a pergunta virou outra |
| a EEPROM da 1.0f migra para a identidade | não há EEPROM nem layout antigo a migrar |

No lugar entraram duas que **têm** como falhar: *deletar e reordenar não deixam relação
ZETA solta* (o remapeamento em RAM continua sendo trabalho de verdade) e *religar descarta
o que foi mexido no aparelho e volta à tabela do app* (a promessa central desta
arquitetura, que quebra se o `Config_Zeta` voltar a ser condicional).

### O que continua em aberto

1. **Numa sessão de setembro a VM do Cronus rodou a 16,1 ms por volta** em vez de 10 ms, e
   todos os tempos saíram 1,63× mais longos. Não é reproduzível e o script não pode medir a
   própria velocidade. Se os tempos saírem longos, confira a largura da rampa no PLOT do
   Device Monitor — rampa larga significa volta longa.

### Trazendo a configuração de um Cronus da linha antiga

**Exportar / importar → Importar backup do Cronus (.znbk)** lê o backup que o Zen Studio
salva e cria um jogo por slot com os MODs que estavam na EEPROM. Isso continua funcionando
e passou a ter um uso só: **migrar da linha com EEPROM para esta.** Um Cronus rodando o
D-Sig RAM não tem nada na EEPROM para exportar.

Nome dos domínios, cores, anotações, ZETA, GAMA BLOK, FINALIZA e VE não ficavam na EEPROM e
não vêm junto.

## Para quem for mexer no código

| arquivo | o que é |
|---|---|
| `index.html` | o app, página única, com o script embutido como template |
| `D-Sig.gpc` | o script avulso, sem comentários, pronto para o Zen Studio |
| `ferramentas/D-Sig.fonte.gpc` | **o mesmo script, comentado.** É o arquivo que se edita |
| `ferramentas/embutir.py` | **a única ferramenta de publicação** |
| `ferramentas/testa_sim.py` | o portão: as 39 verificações, que **executam** o script |
| `ferramentas/sim/` | o simulador — transpila o GPC para C e roda os cenários |
| `ferramentas/decodifica.py` | lê um `.znbk` da linha antiga e mostra os MODs de cada slot |

```bash
cd ferramentas && python3 embutir.py
```

O `embutir.py` audita a estrutura e roda o portão de comportamento. **Se ele fechar, nada
foi publicado.** Precisa de `python3`, `gcc`, e `npm i -g jsdom playwright`.

Quatro regras que o projeto segue e que as auditorias impõem:

1. **O `D-Sig.gpc` publicado e o template dentro do `index.html` têm o mesmo SHA-256.** O
   app é a fonte única; o avulso é cópia.
2. **A versão nunca anda para trás.** Ela identifica a publicação, não o conteúdo.
3. **Teste que não consegue reprovar não prova nada.** Toda verificação do portão foi
   conferida contra um script deliberadamente quebrado.
4. **Nenhum `get_pvar` ou `set_pvar`, em lugar nenhum.** É a regra que define este
   projeto, e o `embutir.py` recusa publicar se um deles voltar — um só reintroduz em
   silêncio a arquitetura que saiu.

O [`LEIAME.md`](LEIAME.md) é o diário de engenharia: a arquitetura, o layout de bits, as
medições, e cada decisão com o motivo e o que ela substituiu. É longo de propósito.

O [`COMPORTAMENTO.md`](COMPORTAMENTO.md) é o estudo de resposta: quantos milissegundos cada
função leva, medido função por função, e as sete regras que esses números sustentam. É o
mesmo arquivo nas duas linhas do projeto.

O [`MANUAL.md`](MANUAL.md) é o manual de funções e regras: o que cada função faz, em que
condições e em quantos milissegundos, seção por seção, na ordem em que o sinal atravessa o
motor. Também é o mesmo arquivo nas duas linhas.

## Sobre o uso

O D-Sig RAM é um **roteador de sinais e automatizador de sequências**: ele encaminha
entradas do seu controle para saídas, com tempo e condição. Não há nele nada de assistência
de mira, leitura de memória do jogo ou interação com o servidor.

O que você faz com isso é sua responsabilidade. Muitos jogos online proíbem entrada
automatizada nos termos de uso, e a punição é entre você e eles.

## A mascote

É uma **vespa-marinha**, uma água-viva em forma de cubo. Os tentáculos saem dos quatro
cantos — os quatro passos do TURBO e os quatro domínios —, ela não tem cérebro central
(são quatro centros nervosos, cada um decidindo por si, como os MODs) e o toque dela é uma
descarga, o raio do logo. O ícone do app continua sendo o D; ela aparece onde há espaço.

## Licença

**[CC BY-NC 4.0](LICENSE)** — Creative Commons Atribuição-NãoComercial 4.0 Internacional.

| | |
|---|---|
| **Pode** | usar, copiar, adaptar e redistribuir o script, o app e as ferramentas |
| **Desde que** | dê o crédito ao D-Sig e indique o que mudou |
| **Não pode** | vender o script, o app ou uma versão modificada deles, nem usá-los com fins comerciais |

O texto legal completo está no arquivo [`LICENSE`](LICENSE).
