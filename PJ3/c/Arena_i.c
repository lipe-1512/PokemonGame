/* WARNING if type checker is not performed, translation could contain errors ! */

#include "Arena.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

Arena__ETAPA Arena__fase;
Arena__JOGADOR Arena__turno;
Arena__JOGADOR Arena__vencedor;
bool Arena__energia_usada;
Arena__ZONA Arena__zona[40];
int32_t Arena__ordem[40];
int32_t Arena__dano[40];
int32_t Arena__energia[40];
Arena__CARTA Arena__carta[40];
int32_t Arena__relogio;
/* Clause INITIALISATION */
void Arena__INITIALISATION(void)
{
    
    unsigned int i = 0;
    Arena__fase = Arena__preparacao;
    Arena__turno = Arena__um;
    Arena__vencedor = Arena__um;
    Arena__energia_usada = false;
    for(i = 0; i <= 39;i++)
    {
        Arena__zona[i] = Arena__compra;
    }
    for(i = 0; i <= 39;i++)
    {
        Arena__ordem[i] = 0;
    }
    for(i = 0; i <= 39;i++)
    {
        Arena__dano[i] = 0;
    }
    for(i = 0; i <= 39;i++)
    {
        Arena__energia[i] = 0;
    }
    Arena__relogio = 20;
    for(i = 0; i <= 39;i++)
    {
        Arena__carta[i] = Arena__agua;
    }
    Arena__carta[0] = Arena__squirtle;
    Arena__carta[1] = Arena__agua;
    Arena__carta[2] = Arena__agua;
    Arena__carta[3] = Arena__wartotle;
    Arena__carta[4] = Arena__agua;
    Arena__carta[5] = Arena__squirtle;
    Arena__carta[6] = Arena__agua;
    Arena__carta[7] = Arena__agua;
    Arena__carta[8] = Arena__wartotle;
    Arena__carta[9] = Arena__agua;
    Arena__carta[10] = Arena__squirtle;
    Arena__carta[11] = Arena__agua;
    Arena__carta[12] = Arena__agua;
    Arena__carta[13] = Arena__blastoise;
    Arena__carta[14] = Arena__agua;
    Arena__carta[15] = Arena__squirtle;
    Arena__carta[16] = Arena__agua;
    Arena__carta[17] = Arena__agua;
    Arena__carta[18] = Arena__pocao;
    Arena__carta[19] = Arena__agua;
    Arena__carta[20] = Arena__elekid;
    Arena__carta[21] = Arena__raio;
    Arena__carta[22] = Arena__raio;
    Arena__carta[23] = Arena__electabuzz;
    Arena__carta[24] = Arena__raio;
    Arena__carta[25] = Arena__elekid;
    Arena__carta[26] = Arena__raio;
    Arena__carta[27] = Arena__raio;
    Arena__carta[28] = Arena__electabuzz;
    Arena__carta[29] = Arena__raio;
    Arena__carta[30] = Arena__elekid;
    Arena__carta[31] = Arena__raio;
    Arena__carta[32] = Arena__raio;
    Arena__carta[33] = Arena__electivire;
    Arena__carta[34] = Arena__raio;
    Arena__carta[35] = Arena__elekid;
    Arena__carta[36] = Arena__raio;
    Arena__carta[37] = Arena__raio;
    Arena__carta[38] = Arena__pocao;
    Arena__carta[39] = Arena__raio;
}

/* Clause OPERATIONS */

void Arena__iniciar(int32_t semente)
{
    {
        int32_t ii;
        int32_t posicao;
        
        ii = 0;
        posicao = 0;
        while((ii) < (40))
        {
            posicao = (1+(((ii) * (1+18 * (((semente) / 20) % 2))+((semente) % 20)) % 20));
            Arena__ordem[ii] = posicao;
            if((posicao) <= (5))
            {
                Arena__zona[ii] = Arena__mao;
            }
            else if((posicao) <= (11))
            {
                Arena__zona[ii] = Arena__premio;
            }
            else
            {
                Arena__zona[ii] = Arena__compra;
            }
            ii = ii+1;
        }
    }
    Arena__fase = Arena__comprar;
}

void Arena__comprar_carta(int32_t ii)
{
    Arena__zona[ii] = Arena__mao;
    Arena__ordem[ii] = Arena__relogio+1;
    Arena__relogio = Arena__relogio+1;
    Arena__fase = Arena__principal;
}

void Arena__compra_impossivel(void)
{
    if(Arena__turno == Arena__um)
    {
        Arena__vencedor = Arena__dois;
    }
    else
    {
        Arena__vencedor = Arena__um;
    }
    Arena__fase = Arena__encerrada;
}

void Arena__definir_ativo(int32_t ii)
{
    Arena__zona[ii] = Arena__ativo;
    Arena__ordem[ii] = Arena__relogio+1;
    Arena__relogio = Arena__relogio+1;
}

void Arena__baixar_no_banco(int32_t ii)
{
    Arena__zona[ii] = Arena__banco;
    Arena__ordem[ii] = Arena__relogio+1;
    Arena__relogio = Arena__relogio+1;
}

void Arena__ligar_energia(int32_t ii, int32_t alvo)
{
    Arena__zona[ii] = Arena__consumida;
    Arena__energia[alvo] = Arena__energia[alvo]+1;
    Arena__energia_usada = true;
}

void Arena__usar_pocao(int32_t ii, int32_t alvo)
{
    Arena__zona[ii] = Arena__consumida;
    Arena__dano[alvo] = 0;
}

void Arena__evoluir(int32_t ii, int32_t alvo)
{
    {
        Arena__CARTA antiga;
        
        antiga = Arena__carta[alvo];
        Arena__carta[alvo] = Arena__carta[ii];
        Arena__carta[ii] = antiga;
    }
    Arena__zona[ii] = Arena__descarte;
    Arena__ordem[ii] = Arena__relogio+1;
    Arena__relogio = Arena__relogio+1;
}

void Arena__atacar(int32_t ii, int32_t alvo)
{
    {
        Arena__CARTA atacante;
        int32_t valor;
        
        atacante = Arena__carta[ii];
        switch(atacante)
        {
            case Arena__squirtle : {
                
                valor = 30;
                break;
            }
            case Arena__wartotle : {
                
                valor = 50;
                break;
            }
            case Arena__elekid : {
                
                valor = 40;
                break;
            }
            case Arena__electabuzz : {
                
                valor = 80;
                break;
            }
            case Arena__blastoise : {
                
                valor = 150;
                break;
            }case Arena__electivire : {
                
                valor = 150;
                break;
            }
            default : {
                
                valor = 0;
                break;
            }
        }
        Arena__dano[alvo] = Arena__dano[alvo]+valor;
    }
    Arena__fase = Arena__batalha;
}

void Arena__passar_turno(int32_t ii)
{
    if(Arena__turno == Arena__um)
    {
        Arena__turno = Arena__dois;
    }
    else
    {
        Arena__turno = Arena__um;
    }
    Arena__energia_usada = false;
    Arena__fase = Arena__comprar;
}

void Arena__resolver_nocaute(int32_t alvo, int32_t premiada, Arena__JOGADOR oponente)
{
    {
        int32_t kk;
        bool fim;
        Arena__ZONA localizacao;
        
        fim = true;
        kk = 0;
        localizacao = Arena__compra;
        while((kk) < (40))
        {
            localizacao = Arena__zona[kk];
            if(((((((Arena__turno == Arena__um) &&
                                ((kk) < (20)))) ||
                        (((Arena__turno == Arena__dois) &&
                                ((kk) >= (20)))))) &&
                (localizacao == Arena__premio)) &&
            ((kk) != (premiada)))
            {
                fim = false;
            }
            kk = kk+1;
        }
        if(fim == false)
        {
            fim = true;
            kk = 0;
            localizacao = Arena__compra;
            while((kk) < (40))
            {
                localizacao = Arena__zona[kk];
                if((((((oponente == Arena__um) &&
                                ((kk) < (20)))) ||
                        (((oponente == Arena__dois) &&
                                ((kk) >= (20)))))) &&
                (localizacao == Arena__banco))
                {
                    fim = false;
                }
                kk = kk+1;
            }
        }
        if(fim == true)
        {
            Arena__vencedor = Arena__turno;
            Arena__fase = Arena__encerrada;
        }
        else
        {
            Arena__turno = oponente;
            Arena__fase = Arena__reposicao;
        }
    }
    Arena__zona[alvo] = Arena__descarte;
    Arena__zona[premiada] = Arena__mao;
    Arena__ordem[alvo] = Arena__relogio+1;
    Arena__ordem[premiada] = Arena__relogio+2;
    Arena__relogio = Arena__relogio+2;
    Arena__dano[alvo] = 0;
    Arena__energia[alvo] = 0;
    Arena__energia_usada = false;
}

void Arena__promover(int32_t ii)
{
    Arena__zona[ii] = Arena__ativo;
    if(Arena__fase == Arena__reposicao)
    {
        Arena__fase = Arena__comprar;
    }
}

void Arena__consultar_vencedor(Arena__JOGADOR *vv)
{
    (*vv) = Arena__vencedor;
}

void Arena__consultar_carta(int32_t ii, Arena__CARTA *cc, Arena__ZONA *zz, int32_t *pos, int32_t *dd, int32_t *ee)
{
    (*cc) = Arena__carta[ii];
    (*zz) = Arena__zona[ii];
    (*pos) = Arena__ordem[ii];
    (*dd) = Arena__dano[ii];
    (*ee) = Arena__energia[ii];
}

void Arena__consultar_turno(Arena__ETAPA *ff, Arena__JOGADOR *jj)
{
    (*ff) = Arena__fase;
    (*jj) = Arena__turno;
}

