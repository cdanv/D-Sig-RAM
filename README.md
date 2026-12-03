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
| MODs por script | **20** |
| Saídas por MOD | **2** no DIRECT e no STATIC; **4 passos** no TURBO |
| Domínios | **4** |
| Nome do jogo no OLED | 34 caracteres (17 por linha, quebrados na palavra) |
| Nome de domínio no OLED | 9 caracteres |

São 20 MODs por script. O número **não** vem mais da memória do aparelho: vem do tamanho
do script compilado e da largura das máscaras de estado, que guardam um bit por MOD num
inteiro de 32 — o que põe a parede em 31, com o bit do sinal de fora.

O Cronus guarda **256 KB** de script no total, e um D-Sig RAM com 20 MODs ocupa cerca de
**49,6 KB** estimados: cabem **5**. Cada MOD a mais custa perto de 950 bytes, então 30 MODs
seriam ~59 KB e caberiam **4**. Mais MODs e mais slots são objetivos que se contrariam, e a
conta acima é a que decide entre eles.

**O que não sobrevive ao desligamento:** tudo. É o ponto do projeto.

## Estado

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
nova: o script está em ~76% do limite de 64 KB por slot, e os 31 MODs vão engordar todas
as árvores em 55%.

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

Cada publicação passa por um portão de **28 verificações** que executam o script num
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
| `ferramentas/testa_sim.py` | o portão: as 28 verificações, que **executam** o script |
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
