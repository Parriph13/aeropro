#include <iostream>
#include <mysql/mysql.h>
#include <string>
#include <cstring>
#include <limits>
#include "../include/airport_St.h"
#include "../include/db.h"

using namespace std;

template<typename T>
T read_number(const string& prompt) {
    T value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Entrada inválida. Digite novamente.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

airport_St cad_airport() {
    airport_St ap;
    cout << "Digite o IATA do aeroporto: ";
    getline(cin, ap.cod_iata);
    cout << "\nDigite o nome do aeroporto: ";
    getline(cin, ap.name_airport);
    cout << "\nDigite a localizacao do aeroporto: ";
    getline(cin, ap.location);
    cout << "\nDigite o pais do aeroporto: ";
    getline(cin, ap.country);
    ap.total_passenger = read_number<int>("\nDigite o total de passageiros do aeroporto: ");
    cout << "\n";
    return ap;
}

void insert_airport(MYSQL* conn, const airport_St& ap) {
    MYSQL_STMT *stmt;
    MYSQL_BIND bind[5];

    stmt = mysql_stmt_init(conn);
    if (!stmt) {
        cerr << "Erro ao inicializar statement!" << endl;
        return;
    }

    const char* query = "INSERT INTO airport_tab (cod_iata, name_airport, location, country, total_passenger) VALUES (?, ?, ?, ?, ?)";
    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        cerr << "Erro ao preparar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;        
    }

    memset(bind, 0, sizeof(bind));

    // Buffers
    char iata_buf[10], name_buf[100], location_buf[100], country_buf[100];
    strncpy(iata_buf, ap.cod_iata.c_str(), sizeof(iata_buf)-1); iata_buf[sizeof(iata_buf)-1] = '\0';
    strncpy(name_buf, ap.name_airport.c_str(), sizeof(name_buf)-1); name_buf[sizeof(name_buf)-1] = '\0';
    strncpy(location_buf, ap.location.c_str(), sizeof(location_buf)-1); location_buf[sizeof(location_buf)-1] = '\0';
    strncpy(country_buf, ap.country.c_str(), sizeof(country_buf)-1); country_buf[sizeof(country_buf)-1] = '\0';

    // Bind
    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = iata_buf;
    bind[0].buffer_length = strlen(iata_buf);

    bind[1].buffer_type = MYSQL_TYPE_STRING;
    bind[1].buffer = name_buf;
    bind[1].buffer_length = strlen(name_buf);

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = location_buf;
    bind[2].buffer_length = strlen(location_buf);

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = country_buf;
    bind[3].buffer_length = strlen(country_buf);

    bind[4].buffer_type = MYSQL_TYPE_LONG;
    bind[4].buffer = (char*)&ap.total_passenger;
    bind[4].is_null = 0;
    bind[4].length = 0;

    if (mysql_stmt_bind_param(stmt, bind)) {
        cerr << "Erro ao vincular parametros: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt)) {
        cerr << "Erro ao executar statement: " << mysql_stmt_error(stmt) << endl;
    } else {
        cout << "✅ Aeroporto inserido com sucesso!" << endl;
    }

    mysql_stmt_close(stmt);
}

void list_airports(MYSQL* conn) {
    MYSQL_STMT *stmt;
    MYSQL_BIND result[5];
    airport_St ap;

    stmt = mysql_stmt_init(conn);
    if (!stmt) {
        cerr << "Erro ao inicializar statement!" << endl;
        return;
    }

    const char* query = "SELECT cod_iata, name_airport, location, country, total_passenger FROM airport_tab";
    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        cerr << "Erro ao preparar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt)) {
        cerr << "Erro ao executar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    char iata_buf[10], name_buf[100], location_buf[100], country_buf[100];
    unsigned long iata_len, name_len, location_len, country_len;

    memset(result, 0, sizeof(result));

    result[0].buffer_type = MYSQL_TYPE_STRING;
    result[0].buffer = iata_buf;
    result[0].buffer_length = sizeof(iata_buf);
    result[0].length = &iata_len;

    result[1].buffer_type = MYSQL_TYPE_STRING;
    result[1].buffer = name_buf;
    result[1].buffer_length = sizeof(name_buf);
    result[1].length = &name_len;

    result[2].buffer_type = MYSQL_TYPE_STRING;
    result[2].buffer = location_buf;
    result[2].buffer_length = sizeof(location_buf);
    result[2].length = &location_len;

    result[3].buffer_type = MYSQL_TYPE_STRING;
    result[3].buffer = country_buf;
    result[3].buffer_length = sizeof(country_buf);
    result[3].length = &country_len;

    result[4].buffer_type = MYSQL_TYPE_LONG;
    result[4].buffer = (char*)&ap.total_passenger;
    result[4].is_null = 0;
    result[4].length = 0;

    if (mysql_stmt_bind_result(stmt, result)) {
        cerr << "Erro ao vincular resultados: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    cout << "\n📋 Lista de Aeroportos:\n";
    cout << "-------------------------------------------------------------\n";
    int fetch_status;
    bool any = false;
    while ((fetch_status = mysql_stmt_fetch(stmt)) == 0) {
        any = true;
        ap.cod_iata = string(iata_buf, iata_len);
        ap.name_airport = string(name_buf, name_len);
        ap.location = string(location_buf, location_len);
        ap.country = string(country_buf, country_len);
        cout << "IATA: " << ap.cod_iata << "\n"
             << "Nome: " << ap.name_airport << "\n"
             << "Localizacao: " << ap.location << "\n"
             << "Pais: " << ap.country << "\n"
             << "Total de Passageiros: " << ap.total_passenger << endl;
        cout << "-------------------------------------------------------------\n";
    }

    if (fetch_status != MYSQL_NO_DATA && fetch_status != 0) {
        cerr << "Erro ao buscar resultados: " << mysql_stmt_error(stmt) << endl;
    } else if (!any) {
        cout << "Nenhum aeroporto encontrado." << endl;
    }

    mysql_stmt_close(stmt);
}