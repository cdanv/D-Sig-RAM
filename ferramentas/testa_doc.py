#!/usr/bin/env python3
"""Confere os NUMEROS e os COMANDOS do README contra o codigo.

POR QUE ISTO EXISTE. Escrevendo o README para o publico eu afirmei que o D-Sig pede
"firmware 2.3.2 ou mais novo". Nao ha nada no projeto que diga isso — eu inventei um
numero porque a frase pedia um. Ninguem teria pego: documentacao nao compila.

Documentacao que mente e pior que documentacao que falta, porque a que falta manda a
pessoa ler o codigo e a que mente a manda confiar. O que este modulo faz e simples:
toda afirmacao VERIFICAVEL do README tem de ser achada no codigo. Se o teto de MODs cair
para 16, ou o combo do menu mudar, ou o portao ganhar uma verificacao, o README reprova
no portao em vez de envelhecer calado.

O QUE ELE NAO FAZ: nao julga prosa. "Serve para separar contextos do mesmo jogo" nao e
verificavel e nao esta aqui. Afirmacao sem fonte no codigo nao entra no README — essa e
a regra que este arquivo impoe, e o jeito de impor e deixar de fora o que nao se checa.

USO:  python3 testa_doc.py <README.md> <D-Sig.gpc> <index.html> [n_verificacoes] [raiz]
      sai 0 se tudo bate; 1 e lista o que divergiu.
      A RAIZ e onde os arquivos prometidos pelo README devem estar; sem ela, a pasta do
      proprio README. Passa-se explicitamente quando o README esta fora do repositorio —
      e e o que as sabotagens fazem.
"""
import os
import re
import sys


def carrega(p):
    return open(p, encoding='utf-8').read()


def numeros_tabela(md, rotulo):
    """Devolve o valor em negrito da linha de tabela cujo primeiro campo casa o rotulo."""
    for ln in md.split('\n'):
        if not ln.startswith('|'):
            continue
        cel = [c.strip() for c in ln.strip('|').split('|')]
        if len(cel) >= 2 and rotulo.lower() in cel[0].lower():
            m = re.search(r'\*\*(\d+)\*\*|(\d+)', cel[1])
            if m:
                return int(m.group(1) or m.group(2))
    return None


def confere(readme, gpc, app, n_verif=None, raiz=None):
    """(ok, lista de divergencias, lista do que foi conferido)"""
    md = carrega(readme)
    g = carrega(gpc)
    a = carrega(app)
    mal, bem = [], []

    def ver(nome, cond, dito, achado):
        if cond:
            bem.append(f'{nome}: {dito}')
        else:
            mal.append(f'{nome}: o README diz {dito!r}, o codigo diz {achado!r}')

    # --- 1. a versao ---------------------------------------------------------
    mv = re.search(r'DS_VERSAO\s*=\s*"(D-Sig RAM [0-9.]+)"', g)
    vcod = mv.group(1).replace('D-Sig RAM ', '') if mv else None
    # o [0-9.]+ guloso comia o ponto final de "**Versão 1.0.12.**" e reprovava a si mesmo
    mr = re.search(r'\*\*Vers[aã]o ([0-9]+(?:\.[0-9]+)*)\.?\*\*', md)
    vdoc = mr.group(1) if mr else None
    ver('versao', vdoc is not None and vdoc == vcod, vdoc, vcod)

    # --- 2. o teto de MODs ---------------------------------------------------
    mm = re.search(r'define\s+MAX_INST\s*=\s*(\d+)', g)
    nm = re.search(r'\bvar NMOD\s*=\s*(\d+)', a)
    teto = int(mm.group(1)) if mm else None
    ver('MAX_INST == NMOD', mm and nm and int(mm.group(1)) == int(nm.group(1)),
        'o mesmo teto nos dois', f'script {mm and mm.group(1)} / app {nm and nm.group(1)}')
    dmods = numeros_tabela(md, 'MODs por script')
    ver('MODs por script', dmods == teto, dmods, teto)
    # o texto corrido tambem afirma o teto
    ver('o texto corrido repete o teto', f'São {teto} MODs por script' in md
        or f'**{teto}**' in md, f'{teto} MODs', teto)

    # --- 3. saidas por MOD ---------------------------------------------------
    # 1.0.1: sao DOIS numeros agora, e a verificacao passou a conferir os dois. Antes ela
    # comparava um numero do README com o tamanho do dst[] do app — o que media a LARGURA
    # DO CAMPO, nao o que cada tipo pode gravar nele. O campo continua com quatro posicoes;
    # quem ganhou limite foi o DIRECT/STATIC. Uma verificacao que so olhasse o dst[]
    # passaria verde com o corte inteiro desfeito.
    #
    # A linha do README diz: "**2** no DIRECT e no STATIC; **4 passos** no TURBO".
    ln_dst = next((l for l in md.split('\n')
                   if l.startswith('|') and 'saídas por mod' in l.lower()), '')
    nums_doc = [int(x) for x in re.findall(r'\*\*(\d+)[^*]*\*\*', ln_dst)]
    # lado do APP: o dst[] tem a largura do campo, e o editor do DELTA oferece
    # (m.tipo===2?[0,1,2,3]:[0,1]) — a segunda lista e o limite do DIRECT/STATIC.
    mdst = re.findall(r"dst:\s*\[([^\]]*)\]", a)
    ndst_app = (len(mdst[0].split(',')) if mdst else None)
    m_ed = re.search(r"\(m\.tipo===2\?\[([0-9,]+)\]:\[([0-9,]+)\]\)\.forEach", a)
    n_turbo_app = len(m_ed.group(1).split(',')) if m_ed else None
    n_ds_app    = len(m_ed.group(2).split(',')) if m_ed else None
    # lado do SCRIPT: o limite do cursor na tela 105 fora do TURBO. Ancorado DENTRO do
    # Mnu_Delta_Dst, e no trecho DEPOIS do ramo do TURBO — um regex solto casava o
    # primeiro Wz_SubCursor++ de qualquer tela do script e media a tela errada.
    i_fn = g.find('function Mnu_Delta_Dst')
    i_el = g.find('DST_TIPO_TURBO', i_fn) if i_fn >= 0 else -1
    corpo = g[i_el:g.find('\nfunction ', i_el)] if i_el >= 0 else ''
    # 1.0.5: o limite deixou de ser literal — o STATIC ganhou uma TERCEIRA linha (o
    # AUTO-FIM) e o DIRECT continua com duas, entao o script calcula o limite por tipo.
    # A base (Work_B = N) e o limite do DIRECT; o degrau para o ESTATC e a linha extra.
    m_cur = re.search(r"Work_B = (\d+);\s*if\(Wz_Tipo == DST_TIPO_ESTATC\) Work_B = (\d+);",
                      corpo)
    n_ds_gpc   = (int(m_cur.group(1)) + 1) if m_cur else None
    extra_gpc  = (int(m_cur.group(2)) - int(m_cur.group(1))) if m_cur else None
    ver('saidas por MOD: DIRECT/STATIC', nums_doc[:1] == [n_ds_app] and n_ds_app == n_ds_gpc,
        f'README {nums_doc[0] if nums_doc else None}',
        f'app {n_ds_app}, cursor do script {n_ds_gpc}')
    # 1.0.5: a linha a mais do STATIC e o AUTO-FIM, e ela tem de existir nos DOIS lados.
    # Sem este laco o script podia ganhar a linha e o app nao oferecer o campo (ou o
    # contrario), que e a divergencia app<->script que mais caro custou neste projeto.
    tem_campo_app = bool(re.search(r"m\.tipo===1\)\{[^}]*'Auto-fim'", a, re.S))
    ver('o AUTO-FIM do STATIC existe no app e no script',
        extra_gpc == 1 and tem_campo_app,
        f'script: {extra_gpc} linha a mais no STATIC', f'app oferece o campo: {tem_campo_app}')
    ver('passos por MOD: TURBO',
        len(nums_doc) > 1 and nums_doc[1] == n_turbo_app == ndst_app,
        f'README {nums_doc[1] if len(nums_doc) > 1 else None}',
        f'app {n_turbo_app}, largura do campo {ndst_app}')

    # --- 4. dominios ---------------------------------------------------------
    ndom_app = len(re.findall(r"MODE_S([1-4])\b", a))
    dom_doc = numeros_tabela(md, 'Domínios')
    ver('dominios', dom_doc == 4 and ndom_app >= 4, dom_doc, 4)

    # --- 5. o tamanho dos nomes ----------------------------------------------
    mdm = re.search(r'\bvar MAXDOM\s*=\s*(\d+)', a)
    maxdom = int(mdm.group(1)) if mdm else None
    dom_n = numeros_tabela(md, 'Nome de dom')
    ver('nome de dominio', dom_n is not None and dom_n == maxdom, dom_n, maxdom)
    # O nome do jogo sai do quebraNome(), que le o OLEDLIN. Era slice(10,20) ate a
    # 1.0.17; o limite passou a ser 2*OLEDLIN, medido da tela em vez de herdado.
    ol = re.search(r'\bvar OLEDLIN\s*=\s*(\d+)', a)
    jogo_cod = 2 * int(ol.group(1)) if ol else None
    jogo_doc = numeros_tabela(md, 'Nome do jogo')
    ver('nome do jogo', jogo_doc is not None and jogo_doc == jogo_cod,
        jogo_doc, jogo_cod)

    # --- 6. (vaga) ------------------------------------------------------------
    # Aqui ficava "a conta da EEPROM": 60 palavras para os MODs + 3 da permutacao + 1 do
    # selo = 64, e o teto de MODs saia dessa divisao. Na D-Sig RAM nao ha EEPROM, nao ha
    # permutacao e nao ha selo — a conta perdeu o objeto. O teto agora e de tamanho de
    # script e de largura de mascara, e quem o confere e a verificacao 2.

    # --- 7. os combos do controle --------------------------------------------
    # O README promete comandos. Promessa de comando se confere achando o comando.
    combos = [
        ('R1 + OPTIONS abre o menu',
         r'event_press\(PS5_OPTIONS\)', r'R1 \+ OPTIONS'),
        ('SHARE 1s grava', r'PS5_SHARE', r'`SHARE`'),
        ('X confirma', r'PS5_CROSS', r'`X`'),
    ]
    for nome, pat_cod, pat_doc in combos:
        if re.search(pat_doc, md):
            ver(nome, re.search(pat_cod, g) is not None, 'o comando existe',
                'nao achei no script')

    # a tabela de troca de dominio: L3/R3, duplo-clique e segurar
    if 'duplo-clique no **L3**' in md:
        ver('troca de dominio pelos analogicos',
            re.search(r'PS5_L3', g) and re.search(r'PS5_R3', g)
            and re.search(r'PS5_L1', g) and re.search(r'PS5_R1', g),
            'L1/L3 e R1/R3 no script', 'falta um deles')

    # --- 8. o numero de verificacoes do portao -------------------------------
    nv_doc = re.search(r'port[aã]o de \*\*(\d+) verifica', md)
    if nv_doc and n_verif is not None:
        ver('verificacoes do portao', int(nv_doc.group(1)) == n_verif,
            nv_doc.group(1), n_verif)
    elif nv_doc:
        bem.append(f'verificacoes do portao: {nv_doc.group(1)} (nao conferido '
                   f'nesta chamada)')

    # --- 9. os arquivos que o README promete ---------------------------------
    # A RAIZ VEM DE FORA, nao do caminho do README. Deduzindo-a do README eu acoplei a
    # verificacao ao lugar do arquivo: um README em pasta temporaria — que e exatamente
    # o que a sabotagem usa — reprovava sozinho, por "index.html inexistente". As
    # sabotagens do firmware e do arquivo fantasma "reprovaram", mas pelo motivo errado,
    # e sabotagem que reprova pelo motivo errado nao provou nada.
    raiz = raiz or os.path.dirname(os.path.abspath(readme))
    for cam in re.findall(r'^\| `([^`]+)`', md, re.M):
        base = os.path.basename(cam)
        achou = os.path.exists(os.path.join(raiz, cam)) or \
            os.path.exists(os.path.join(raiz, base)) or \
            os.path.exists(os.path.join(raiz, '..', base))
        if not achou:
            mal.append(f'arquivo prometido no README e inexistente: {cam}')
        else:
            bem.append(f'arquivo {cam}: existe')

    # --- 10. nada de numero de firmware -------------------------------------
    # Foi exatamente o que eu inventei. Enquanto nao houver fonte, o README nao afirma.
    fw = re.search(r'firmware\s+v?\d+\.\d+', md, re.I)
    if fw:
        mal.append(f'o README afirma {fw.group(0)!r} e o projeto nao tem essa medida '
                   f'em lugar nenhum')
    else:
        bem.append('nenhum numero de firmware afirmado sem fonte')

    return (not mal), mal, bem


if __name__ == '__main__':
    if len(sys.argv) < 4:
        print(__doc__)
        sys.exit(2)
    nv = int(sys.argv[4]) if len(sys.argv) > 4 and sys.argv[4] != '-' else None
    rz = sys.argv[5] if len(sys.argv) > 5 else None
    ok, mal, bem = confere(sys.argv[1], sys.argv[2], sys.argv[3], nv, rz)
    for b in bem:
        print(f'  ok  {b}')
    for m in mal:
        print(f'  XX  {m}')
    print(f'\n  => {len(bem)} afirmacoes do README conferidas contra o codigo'
          if ok else f'\n  => {len(mal)} afirmacoes do README divergem do codigo')
    sys.exit(0 if ok else 1)
