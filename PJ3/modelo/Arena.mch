MACHINE Arena
SETS
    JOGADOR = {um, dois};
    CARTA = {squirtle, wartotle, blastoise, elekid, electabuzz, electivire, agua, raio, pocao};
    ETAPA = {preparacao, comprar, principal, batalha, reposicao, encerrada};
    ZONA = {compra, premio, mao, ativo, banco, descarte, consumida}
DEFINITIONS
    "Arena.def"
CONCRETE_VARIABLES
    fase, turno, vencedor, energia_usada, zona, ordem, dano, energia, carta, relogio
INVARIANT
    fase : ETAPA &
    turno : JOGADOR &
    vencedor : JOGADOR &
    energia_usada : BOOL &
    zona : 0..39 --> ZONA &
    ordem : 0..39 --> 0..1000 &
    dano : 0..39 --> 0..310 &
    energia : 0..39 --> 0..20 &
    carta : 0..39 --> CARTA &
    relogio : 20..1000
INITIALISATION
    fase := preparacao ||
    turno := um ||
    vencedor := um ||
    energia_usada := FALSE ||
    zona := (0..39) * {compra} ||
    ordem := (0..39) * {0} ||
    dano := (0..39) * {0} ||
    energia := (0..39) * {0} ||
    carta := CATALOGO ||
    relogio := 20
OPERATIONS
    iniciar(semente) =
    PRE semente : 0..39 & fase = preparacao
    THEN
        fase := comprar ||
        ordem := %ii.(ii : 0..39 | POS(ii,semente)) ||
        zona := (%ii.(ii : 0..39 & POS(ii,semente)<=5 | mao) \/ %ii.(ii : 0..39 & POS(ii,semente)>5 & POS(ii,semente)<=11 | premio) \/ %ii.(ii : 0..39 & POS(ii,semente)>11 | compra))
    END;

    comprar_carta(ii) =
    PRE ii : 0..39 & fase = comprar & PRIMEIRA(ii,turno,compra) & relogio < 1000
    THEN
        zona(ii) := mao ||
        ordem(ii) := relogio + 1 ||
        relogio := relogio + 1 ||
        fase := principal
    END;

    compra_impossivel =
    PRE fase = comprar & QUANTIDADE(turno,compra) = 0
    THEN
        IF turno = um THEN vencedor := dois ELSE vencedor := um END ||
        fase := encerrada
    END;

    definir_ativo(ii) =
    PRE ii : 0..39 & fase = principal & PRESENTE(ii,turno,mao) & BASICA(ii) & SEM_ATIVO(turno) & relogio < 1000
    THEN
        zona(ii) := ativo ||
        ordem(ii) := relogio + 1 ||
        relogio := relogio + 1
    END;

    baixar_no_banco(ii) =
    PRE ii : 0..39 & fase = principal & PRESENTE(ii,turno,mao) & BASICA(ii) & QUANTIDADE(turno,banco) < 5 & relogio < 1000
    THEN
        zona(ii) := banco ||
        ordem(ii) := relogio + 1 ||
        relogio := relogio + 1
    END;

    ligar_energia(ii,alvo) =
    PRE ii : 0..39 & alvo : 0..39 & fase = principal & PRESENTE(ii,turno,mao) & ENERGIA(ii) & DONO(alvo,turno) & (zona(alvo)=ativo or zona(alvo)=banco) & energia_usada=FALSE & energia(alvo)<20
    THEN
        zona(ii) := consumida ||
        energia(alvo) := energia(alvo)+1 ||
        energia_usada := TRUE
    END;

    usar_pocao(ii,alvo) =
    PRE ii : 0..39 & alvo : 0..39 & fase = principal & PRESENTE(ii,turno,mao) & carta(ii)=pocao & DONO(alvo,turno) & (zona(alvo)=ativo or zona(alvo)=banco) & dano(alvo)>0
    THEN
        zona(ii) := consumida ||
        dano(alvo) := 0
    END;

    evoluir(ii,alvo) =
    PRE ii : 0..39 & alvo : 0..39 & fase = principal & PRESENTE(ii,turno,mao) & DONO(alvo,turno) & (zona(alvo)=ativo or zona(alvo)=banco) & EVOLUCAO(alvo,ii) & relogio < 1000
    THEN
        carta := carta <+ {ii |-> carta(alvo), alvo |-> carta(ii)} ||
        zona(ii) := descarte ||
        ordem(ii) := relogio + 1 ||
        relogio := relogio + 1
    END;

    atacar(ii,alvo) =
    PRE ii : 0..39 & alvo : 0..39 & fase = principal & PRESENTE(ii,turno,ativo) & zona(alvo)=ativo & not(DONO(alvo,turno)) & energia(ii)>=CUSTO(carta(ii)) & dano(alvo)<HP(carta(alvo))
    THEN
        dano(alvo) := dano(alvo)+FORCA(carta(ii)) ||
        fase := batalha
    END;

    passar_turno(ii) =
    PRE ii : 0..39 & PRESENTE(ii,turno,ativo) & (fase=principal or fase=batalha) & !(kk).(kk:0..39 & zona(kk)=ativo & not(DONO(kk,turno)) => dano(kk)<HP(carta(kk)))
    THEN
        IF turno=um THEN turno := dois ELSE turno := um END ||
        energia_usada := FALSE ||
        fase := comprar
    END;

    resolver_nocaute(alvo,premiada,oponente) =
    PRE alvo : 0..39 & premiada : 0..39 & oponente:JOGADOR & oponente/=turno & fase=batalha & PRESENTE(alvo,oponente,ativo) & dano(alvo)>=HP(carta(alvo)) & PRIMEIRA(premiada,turno,premio) & relogio<=998
    THEN
        zona := zona <+ {alvo |-> descarte,premiada |-> mao} ||
        ordem := ordem <+ {alvo |-> relogio+1,premiada |-> relogio+2} ||
        relogio := relogio+2 ||
        dano(alvo) := 0 ||
        energia(alvo) := 0 ||
        energia_usada := FALSE ||
        IF QUANTIDADE(turno,premio)=1 or QUANTIDADE(oponente,banco)=0 THEN vencedor := turno || fase := encerrada ELSE turno := oponente || fase := reposicao END
    END;

    promover(ii) =
    PRE ii : 0..39 & (fase=reposicao or fase=principal) & SEM_ATIVO(turno) & PRESENTE(ii,turno,banco)
    THEN
        zona(ii) := ativo ||
        IF fase=reposicao THEN fase := comprar END
    END;

    vv <-- consultar_vencedor =
    PRE fase=encerrada
    THEN
        vv := vencedor
    END;

    cc,zz,pos,dd,ee <-- consultar_carta(ii) =
    PRE ii : 0..39
    THEN
        cc := carta(ii) ||
        zz := zona(ii) ||
        pos := ordem(ii) ||
        dd := dano(ii) ||
        ee := energia(ii)
    END;

    ff,jj <-- consultar_turno =
    PRE 1=1
    THEN
        ff := fase ||
        jj := turno
    END
END
