#pragma once
#include <string>
#include "db.h"

struct airport_St {
    std::string cod_iata;        // codigo iata
    std::string name_airport;    // nome do aeroporto
    std::string location;        // localizacao (corrigido para bater com o .cpp)
    std::string country;         // pais
    int total_passenger = 0;     // total de passageiros
};

// Funções associadas ao aeroporto
airport_St cad_airport();
void insert_airport(MYSQL* conn, const airport_St& ap);
void list_airports(MYSQL* conn);