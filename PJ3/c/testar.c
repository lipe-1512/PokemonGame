#include "Arena.h"
#include <assert.h>
#include <stdio.h>

static void iniciar(int semente) {
    Arena__INITIALISATION();
    Arena__iniciar(semente);
}

static void verificar_distribuicoes(void) {
    for (int seed = 0; seed < 40; ++seed) {
        iniciar(seed);
        for (int player = 0; player < 2; ++player) {
            int mao = 0, premios = 0, deck = 0, basicos = 0;
            int seen[21] = {0};
            for (int i = player * 20; i < player * 20 + 20; ++i) {
                int pos, damage, energy;
                Arena__CARTA card;
                Arena__ZONA zone;
                Arena__consultar_carta(i, &card, &zone, &pos, &damage, &energy);
                assert(pos >= 1 && pos <= 20 && !seen[pos]);
                seen[pos] = 1;
                mao += zone == Arena__mao;
                premios += zone == Arena__premio;
                deck += zone == Arena__compra;
                basicos += zone == Arena__mao && (card == Arena__squirtle || card == Arena__elekid);
                assert(!damage && !energy);
            }
            assert(mao == 5 && premios == 6 && deck == 9 && basicos >= 1);
        }
    }
}

static void mostrar_campo(int turno, const char *jogada) {
    static const char *nomes[] = {"Squirtle", "Wartortle", "Blastoise",
        "Elekid", "Electabuzz", "Electivire", "Agua", "Raio", "Pocao"};
    static const int hp_base[] = {60, 100, 150, 70, 110, 160, 0, 0, 0};

    printf("\n=== TURNO %d | JOGADOR %d ===\n%s\n", turno, Arena__turno + 1, jogada);
    puts("       Ativo        HP       Energia   Mao   Deck   Premios");
    for (int jogador = 0; jogador < 2; ++jogador) {
        const char *ativo = "-";
        char hp[16] = "-";
        int energia = 0, mao = 0, deck = 0, premios = 0;
        for (int i = jogador * 20; i < (jogador + 1) * 20; ++i) {
            mao += Arena__zona[i] == Arena__mao;
            deck += Arena__zona[i] == Arena__compra;
            premios += Arena__zona[i] == Arena__premio;
            if (Arena__zona[i] == Arena__ativo) {
                int carta = Arena__carta[i];
                int restante = hp_base[carta] - Arena__dano[i];
                ativo = nomes[carta];
                snprintf(hp, sizeof hp, "%d/%d", restante > 0 ? restante : 0, hp_base[carta]);
                energia = Arena__energia[i];
            }
        }
        printf(" J%d    %-11s  %-7s  %5d   %3d   %4d   %7d\n",
               jogador + 1, ativo, hp, energia, mao, deck, premios);
    }
}

static void verificar_nocaute(void) {
    Arena__JOGADOR vencedor;
    iniciar(0);
    Arena__comprar_carta(11);
    Arena__definir_ativo(0);
    Arena__ligar_energia(1, 0);
    Arena__evoluir(3, 0);
    mostrar_campo(1, "Squirtle recebe energia e evolui para Wartortle.");
    assert(Arena__carta[0] == Arena__wartotle && Arena__energia[0] == 1);
    Arena__passar_turno(0);
    Arena__comprar_carta(31);
    Arena__definir_ativo(20);
    Arena__ligar_energia(21, 20);
    Arena__atacar(20, 0);
    mostrar_campo(2, "Elekid ataca Wartortle: 40 de dano.");
    Arena__passar_turno(20);
    Arena__comprar_carta(12);
    Arena__ligar_energia(2, 0);
    Arena__atacar(0, 20);
    mostrar_campo(3, "Wartortle ataca Elekid: 50 de dano.");
    assert(Arena__dano[20] == 50 && Arena__energia[0] == 2);
    Arena__passar_turno(0);
    Arena__comprar_carta(32);
    mostrar_campo(4, "O jogador 2 compra e passa sem atacar.");
    Arena__passar_turno(20);
    Arena__comprar_carta(13);
    Arena__evoluir(13, 0);
    assert(Arena__dano[0] == 40);
    Arena__atacar(0, 20);
    mostrar_campo(5, "Wartortle evolui para Blastoise e nocauteia Elekid.");
    Arena__resolver_nocaute(20, 5, Arena__dois);
    Arena__consultar_vencedor(&vencedor);
    printf("\n*** VITORIA DO JOGADOR %d ***\nPremio coletado. O adversario ficou sem reserva no banco.\n\n", vencedor + 1);
    assert(vencedor == Arena__um && Arena__fase == Arena__encerrada);
    assert(Arena__zona[5] == Arena__mao && Arena__zona[20] == Arena__descarte);
}

static void verificar_falta_de_compra(void) {
    iniciar(0);
    for (int i = 11; i < 20; ++i) {
        Arena__comprar_carta(i);
        if (i == 11) Arena__definir_ativo(0);
        Arena__passar_turno(0);
        Arena__comprar_carta(20+i);
        if (i == 11) Arena__definir_ativo(20);
        Arena__passar_turno(20);
    }
    assert(Arena__fase == Arena__comprar);
    Arena__compra_impossivel();
    assert(Arena__fase == Arena__encerrada && Arena__vencedor == Arena__dois);
}

static void verificar_reposicao_e_pocao(void) {
    iniciar(0);
    Arena__comprar_carta(11);
    Arena__definir_ativo(0);
    Arena__passar_turno(0);
    Arena__comprar_carta(31);
    Arena__definir_ativo(20);
    Arena__ligar_energia(21, 20);
    Arena__atacar(20, 0);
    Arena__passar_turno(20);
    for (int i = 12; i <= 18; ++i) {
        Arena__comprar_carta(i);
        if (i == 15) Arena__baixar_no_banco(i);
        if (i == 16) Arena__ligar_energia(i, 15);
        if (i == 18) {
            Arena__usar_pocao(i, 0);
            assert(Arena__dano[0] == 0);
        }
        Arena__passar_turno(0);
        Arena__comprar_carta(i+20);
        if (i == 18) {
            Arena__evoluir(23, 20);
            Arena__ligar_energia(22, 20);
            Arena__atacar(20, 0);
            Arena__resolver_nocaute(0, 25, Arena__um);
            assert(Arena__fase == Arena__reposicao && Arena__turno == Arena__um);
            Arena__promover(15);
            assert(Arena__zona[15] == Arena__ativo && Arena__energia[15] == 1);
            assert(Arena__fase == Arena__comprar);
        } else {
            Arena__passar_turno(20);
        }
    }
}

int main(void) {
    verificar_distribuicoes();
    puts("OK: 40 sementes, dois jogadores, mao, premios e compra.");
    verificar_nocaute();
    puts("OK: compra, ativo, energia, evolucao, ataque, nocaute, premio e vitoria.");
    verificar_reposicao_e_pocao();
    puts("OK: banco, pocao, nocaute com reposicao e promocao com energia.");
    verificar_falta_de_compra();
    puts("OK: baralho vazio causa derrota na proxima tentativa de compra.");
    return 0;
}

