# Demonstrações textuais da PJ3

Referência: Atelier B Community Edition 24.04.2, força 0. Em Arena, 165 das 191 obrigações ficaram provadas automaticamente. Em Arena_i, foram 104 das 161. A numeração abaixo é a de cada cláusula no Atelier B. Obrigações de prova que diferem apenas pelo ramo de execução compartilham o argumento matemático.

## Arena • 26 obrigações de prova com demonstração textual

| Cláusula | Obrigações de prova | Demonstração |
|---|---|---|
| Initialisation | 5 | CATALOGO contém uma associação para cada inteiro de 0 a 39. Cada chave aparece uma única vez e todos os valores pertencem à enumeração CARTA. Logo é função total com o tipo declarado. |
| Operation_iniciar | 1, 2 | Para cada índice, o módulo 20 produz exatamente um resto de 0 a 19. Somar 1 dá uma única ordem de 1 a 20, contida em 0 a 1000. Os intervalos 1 a 5, 6 a 11 e 12 a 20 particionam essa imagem. Assim a união das três funções atribui exatamente uma zona a cada índice e cobre todo o domínio. |
| WellDefinedness_iniciar | 1, 5, 6, 10 | A semente está em 0 a 39. O quociente inteiro por 20 vale 0 ou 1. O fator multiplicativo vale 1 ou 19. O índice é não negativo, assim como o resto da semente por 20. Portanto o dividendo do módulo final é não negativo e os divisores 20 e 2 são positivos. |
| Operation_atacar | 1 | Pela guarda, o dano anterior é menor que o HP do alvo. O maior HP é 160, logo o dano anterior é no máximo 159. O ataque acrescenta de 0 a 150, dando no máximo 309, dentro de 0 a 310. A sobrescrita altera somente o índice válido do alvo e conserva a totalidade da função. |
| Operation_resolver_nocaute | 1, 2, 6, 7 | O alvo e o prêmio são índices diferentes, pois têm zonas distintas no estado anterior. As duas novas associações de zona são unívocas e têm valores descarte e mão. As ordens recebem relógio + 1 e + 2. A guarda relógio ≤ 998 e o limite inferior 20 garantem valores em 0 a 1000. Cada sobrescrita preserva o domínio original nos dois ramos da decisão. |
| WellDefinednessPrecondition_compra_impossivel | 3 | As cartas da pilha de compra são um subconjunto de 0 a 39. Todo subconjunto desse conjunto finito é finito e admite cardinalidade. |
| WellDefinednessPrecondition_baixar_no_banco | 9 | O filtro pelo dono e pela zona banco seleciona um subconjunto de 0 a 39. Logo a cardinalidade usada na comparação com 5 está definida. |
| WellDefinedness_resolver_nocaute | 3, 6 | Tanto os prêmios do atacante quanto as cartas do banco adversário pertencem ao conjunto finito de índices. Filtrar seus elementos preserva a finitude. |
| WellDefinednessPrecondition_atacar | 9, 10, 15, 16 | CUSTO e HP enumeram uma associação para cada um dos nove valores de CARTA, com chaves distintas. São funções. Como carta é total nos índices válidos, carta(ii) pertence ao domínio de CUSTO e carta(alvo) ao de HP. |
| WellDefinedness_atacar | 5, 6 | A tabela FORCA usa os mesmos nove argumentos distintos. Portanto é função e está definida para carta(ii). |
| WellDefinednessPrecondition_passar_turno | 9, 10 | Para todo kk no intervalo do quantificador, carta(kk) pertence a CARTA. A tabela HP é funcional e cobre CARTA. |
| WellDefinednessPrecondition_resolver_nocaute | 7, 8 | O índice alvo está entre 0 e 39, logo carta(alvo) pertence ao domínio da função total HP. |

## Arena_i • 57 obrigações de prova com demonstração textual

**Initialisation.1.** Os quarenta índices recebem primeiro o valor água e depois, cada um em sua própria atribuição, exatamente o valor correspondente de CATALOGO. Fixado qualquer índice, sua última escrita determina a carta final. Fora do intervalo nenhuma associação existe. Pela igualdade ponto a ponto, a tabela concreta coincide com a abstrata.

**Operation_iniciar.7, 9–12, 16–19, 21, 23–26, 31 e 32.** Antes da primeira iteração, o prefixo processado é vazio. Assuma que, antes da iteração ii, cada índice menor que ii tem a ordem POS e a zona de seu intervalo. A iteração escreve somente no índice ii, que está no domínio das duas tabelas. O valor POS está entre 1 e 20 e cada nova zona pertence a ZONA, preservando os tipos totais. Para qualquer kk no prefixo ampliado, ou kk é menor que ii, caso coberto pela hipótese, ou kk é ii e recebe precisamente a ordem e a zona calculadas. Nos três ramos, a condição do ramo exclui os outros dois intervalos. Ao sair, ii vale 40 e o prefixo inclui todos os índices. As tabelas coincidem com as funções abstratas em todo o domínio. A variante 40 − ii cai uma unidade por repetição.

**WellDefinedness_iniciar.3, 7, 8, 12, 15, 19, 20, 24, 27, 31, 34 e 38.** As ocorrências de POS no corpo e no invariante usam um índice corrente válido ou um índice do prefixo já processado. Ambos são não negativos. A divisão da semente por 20 dá 0 ou 1. Multiplicar o índice por 1 ou 19 e somar um resto de 0 a 19 dá um inteiro não negativo. Os módulos usam divisores estritamente positivos. Para os índices válidos, mesmo o maior dividendo é no máximo 39 × 19 + 19 = 760.

**Operation_evoluir.1.** A carta da mão e o alvo estão em zonas distintas, logo os índices diferem. A variável antiga guarda o valor inicial do alvo. A primeira escrita coloca a carta da mão no alvo e a segunda coloca antiga na mão. Como os índices diferem e a leitura necessária foi preservada, o resultado nas duas posições é exatamente o da sobrescrita paralela. Todas as demais posições conservam o valor inicial.

**Operation_atacar.5 e 6.** No ramo compartilhado por blastoise e electivire, FORCA vale 150 para cada alternativa. No ramo residual só podem ocorrer agua, raio e pocao, cada uma com FORCA igual a zero. Os outros ramos correspondem diretamente às entradas 30, 50, 40 e 80. Portanto, para qualquer valor de CARTA, valor = FORCA(atacante). Somar esse valor ao mesmo dano anterior no mesmo índice gera a função de dano especificada.

**Operation_resolver_nocaute.4, 6, 13 e 15.** No início de cada busca, o prefixo examinado é vazio e fim é verdadeiro. Na primeira busca, o predicado procurado é “outro prêmio do jogador do turno”. Na segunda, é “carta no banco do adversário”. Por indução, fim é verdadeiro exatamente quando nenhum índice já examinado satisfaz o predicado da busca. Se o índice corrente o satisfaz, esse índice testemunha a existência e a atribuição FALSE é correta. Caso contrário, ampliar o prefixo conserva o resultado anterior. Isso prova ambos os sentidos da equivalência. Cada variante é 40 − kk e diminui uma unidade.

**Operation_resolver_nocaute.19, 20, 24, 25, 29–34, 38 e 39.** Nas duas tabelas, alvo e premiada são índices distintos por pertencerem a jogadores diferentes e terem zonas diferentes. As duas escritas sequenciais em zona equivalem às associações simultâneas descarte e mão. As escritas em ordem usam o mesmo valor antigo de relógio, pois o incremento ocorre depois de ambas. Para todo terceiro índice, nenhuma das tabelas muda. O argumento vale para todos os ramos.

**Operation_resolver_nocaute.21–23, 26–28 e 35–37.** A guarda garante que premiada já pertence ao conjunto de prêmios do atacante. Portanto não existir outro prêmio equivale a esse conjunto ter cardinalidade 1. Quando existe outro prêmio, a segunda busca deixa fim verdadeiro exatamente se o banco adversário está vazio. Logo o resultado final das buscas equivale à disjunção abstrata “um único prêmio ou banco adversário vazio”. As obrigações de prova que cruzam a escolha de encerramento de um lado com reposição do outro têm hipóteses contraditórias. Nos ramos possíveis, ambos os lados atribuem o mesmo vencedor e fase ou o mesmo turno e fase. As buscas consultam o estado anterior à movimentação das cartas.

As fontes das obrigações e seus estados automáticos acompanham este documento em `validacao`. As demonstrações textuais explicam as obrigações de prova que continuam aparecendo como Unproved na ferramenta.
