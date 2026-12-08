# Pokémon TCG • PJ3

Este projeto reúne o contrato da partida em `modelo/Arena.mch`, as definições compartilhadas em `modelo/Arena.def` e o refinamento executável em `modelo/Arena_i.imp`. As 15 operações incluem preparação, compra, escolha do ativo, banco, energia, poção, evolução, ataque, passagem de turno, nocaute, reposição e consultas. A implementação usa vetores de tamanho fixo, enumerações, atribuições e laços com invariantes e variantes.

## Relação com a PJ2

A referência são os quatro componentes da PJ2. O catálogo reproduz as duas famílias evolutivas, HP, dano e custos de `cards`. A distribuição reproduz os dois baralhos de 20 cartas de `decks`. As zonas e seus movimentos correspondem a `Jogadores`. Fase, turno, nocaute e vitória correspondem a `jogoPokemon`.

O encadeamento formal desta entrega é **Arena_i REFINES Arena**. A consolidação alterou as assinaturas das operações. Um índice de 0 a 39 identifica a posição física de uma carta. O jogador da ação é o dono do turno. A compra normal e a derrota por falta de carta têm operações próprias. A ligação com as quatro máquinas anteriores é uma correspondência de projeto, sem prova de refinamento entre os dois contratos. O painel VisB da PJ2 usa a interface antiga.

## Como a partida funciona

Os índices 0 a 19 pertencem ao primeiro jogador e 20 a 39 ao segundo. Cada índice tem uma zona e um número de ordem. A menor ordem entre as cartas na pilha de compra indica o topo. Duas cópias de Squirtle podem ocupar posições diferentes e ter contadores independentes. Na evolução, o código troca os valores das cartas da mão e do campo e descarta a carta anterior. O Pokémon evoluído conserva o dano e a energia da posição em campo.

`iniciar` recebe uma semente entre 0 e 39. Ela escolhe uma rotação e um sentido de percurso, aplicados aos dois baralhos. Cada jogador recebe cinco cartas na mão, incluindo pelo menos um básico, seis prêmios e nove cartas na pilha de compra. A semente permite repetir uma partida e restringe as distribuições a uma família finita. Os dois baralhos usam a mesma permutação.

A compra abre a fase principal. O jogador pode colocar um básico como ativo ou no banco, ligar uma energia por turno, evoluir ou usar poção. O ataque exige a energia indicada e mantém a energia ligada. O nocaute concede um prêmio. A partida termina quando esse era o último prêmio ou quando o adversário ficou sem reposição no banco. Se houver reposição, o defensor promove um Pokémon e inicia sua compra. Um jogador que começa a compra com a pilha vazia perde.

## Abrir e verificar no Atelier B

1. Crie um projeto de software e adicione os componentes existentes `modelo/Arena.mch` e `modelo/Arena_i.imp`. Mantenha `Arena.def` ao lado dos dois fontes.
2. Execute a checagem de tipos e a geração de obrigações nos dois componentes. Execute também a checagem B0 de `Arena_i`.
3. Execute o provador automático em força 0 para reproduzir os totais em `validacao/provas_final.txt`. O arquivo `PROVAS.md` associa os identificadores pendentes às demonstrações textuais.

## Gerar C e testar

A partir da pasta `modelo`, com o diretório de executáveis do Atelier B disponível no PATH:

```powershell
b2c -I . -C ../c -p C9X Arena.mch Arena_i.imp
```

A partir de `c`, com um compilador C99 disponível:

```powershell
clang -std=c99 -Wall -Werror Arena_i.c testar.c -o testar.exe
./testar.exe
```

`Arena_i.c` e `Arena.h` são os arquivos emitidos pelo Atelier B. O programa `testar.c` chama a API em estados que atendem aos predicados PRE do contrato. Uma interface interativa que chame o C deve verificar esses predicados antes de habilitar cada ação. Por exemplo, para comprar, precisa fornecer o índice da carta do topo pertencente ao jogador do turno. A checagem B0 e os testes foram executados com Atelier B Community Edition 24.04.2 e Clang para Windows.
