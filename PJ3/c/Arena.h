#ifndef _Arena_h
#define _Arena_h

#include <stdint.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    Arena__um,
    Arena__dois
    
} Arena__JOGADOR;
#define Arena__JOGADOR__max 2
typedef enum
{
    Arena__squirtle,
    Arena__wartotle,
    Arena__blastoise,
    Arena__elekid,
    Arena__electabuzz,
    Arena__electivire,
    Arena__agua,
    Arena__raio,
    Arena__pocao
    
} Arena__CARTA;
#define Arena__CARTA__max 9
typedef enum
{
    Arena__preparacao,
    Arena__comprar,
    Arena__principal,
    Arena__batalha,
    Arena__reposicao,
    Arena__encerrada
    
} Arena__ETAPA;
#define Arena__ETAPA__max 6
typedef enum
{
    Arena__compra,
    Arena__premio,
    Arena__mao,
    Arena__ativo,
    Arena__banco,
    Arena__descarte,
    Arena__consumida
    
} Arena__ZONA;
#define Arena__ZONA__max 7

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern Arena__ETAPA Arena__fase;
extern Arena__JOGADOR Arena__turno;
extern Arena__JOGADOR Arena__vencedor;
extern bool Arena__energia_usada;
extern Arena__ZONA Arena__zona[40];
extern int32_t Arena__ordem[40];
extern int32_t Arena__dano[40];
extern int32_t Arena__energia[40];
extern Arena__CARTA Arena__carta[40];
extern int32_t Arena__relogio;
extern void Arena__INITIALISATION(void);

/* Clause OPERATIONS */

extern void Arena__iniciar(int32_t semente);
extern void Arena__comprar_carta(int32_t ii);
extern void Arena__compra_impossivel(void);
extern void Arena__definir_ativo(int32_t ii);
extern void Arena__baixar_no_banco(int32_t ii);
extern void Arena__ligar_energia(int32_t ii, int32_t alvo);
extern void Arena__usar_pocao(int32_t ii, int32_t alvo);
extern void Arena__evoluir(int32_t ii, int32_t alvo);
extern void Arena__atacar(int32_t ii, int32_t alvo);
extern void Arena__passar_turno(int32_t ii);
extern void Arena__resolver_nocaute(int32_t alvo, int32_t premiada, Arena__JOGADOR oponente);
extern void Arena__promover(int32_t ii);
extern void Arena__consultar_vencedor(Arena__JOGADOR *vv);
extern void Arena__consultar_carta(int32_t ii, Arena__CARTA *cc, Arena__ZONA *zz, int32_t *pos, int32_t *dd, int32_t *ee);
extern void Arena__consultar_turno(Arena__ETAPA *ff, Arena__JOGADOR *jj);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _Arena_h */
