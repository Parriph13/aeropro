#pragma once

#include <string>
#include "db.h"

struct aircraft {
    int id = 0;
    std::string unique_ident;   // identificador Único
    std::string model;          // modelo
    std::string type;           // tipo
    std::string manufacturer;   // fabricante
    std::string country;        // pais
    double length = 0.0;        // comprimento
    double wingspan = 0.0;      // envergadura
    double mtow = 0.0;          // max takeoff weight
};

aircraft cad_aircraft();
void insert_aircraft(MYSQL* conn, const aircraft& ac);
void list_aircraft(MYSQL* conn);word