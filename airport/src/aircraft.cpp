#include <iostream>
#include <mysql/mysql.h>
#include <string>
#include <cstring>
#include <limits>
#include "../include/aircraft.h"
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

aircraft cad_aircraft() {
    aircraft ac;
    cout << "Digite o identificador unico da aeronave: ";
    getline(cin, ac.unique_ident);
    cout << "Digite o modelo da aeronave: ";
    getline(cin, ac.model);

    char type_input;
    do {
        cout << "Digite o tipo da aeronave (C - Comercial, M - Militar, P - Privada): ";
        cin >> type_input;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // garante limpeza do buffer
        type_input = toupper(type_input);
        if (type_input == 'C') {
            ac.type = "Comercial";
            break;
        } else if (type_input == 'M') {
            ac.type = "Militar";
            break;
        } else if (type_input == 'P') {
            ac.type = "Privada";
            break;
        } else {
            cout << "Tipo inválido. Tente novamente.\n";
        }
    } while (true);

    cout << "Digite o fabricante da aeronave: ";
    getline(cin, ac.manufacturer);
    cout << "Digite o país de origem da aeronave: ";
    getline(cin, ac.country);
    ac.length = read_number<double>("Digite o comprimento da aeronave (em metros): ");
    ac.wingspan = read_number<double>("Digite a envergadura da aeronave (em metros): ");
    ac.mtow = read_number<double>("Digite o peso máximo de decolagem (MTOW) em kg: ");

    return ac;
}

void insert_aircraft(MYSQL* conn, const aircraft& ac) {
    MYSQL_STMT *stmt;
    MYSQL_BIND bind[8]; // 8 campos: unique_ident, model, type, manufacturer, country_origin, length, wingspan, mtow

    stmt = mysql_stmt_init(conn);
    if (!stmt) {
        cerr << "Erro ao inicializar statement!" << endl;
        return;
    }

    const char* query = "INSERT INTO aircraft (unique_ident, model, type, manufacturer, country_origin, length, wingspan, mtow) VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        cerr << "Erro ao preparar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    memset(bind, 0, sizeof(bind));

    char ident_buf[200], model_buf[100], type_buf[50], manuf_buf[100], country_buf[100];
    strncpy(ident_buf, ac.unique_ident.c_str(), sizeof(ident_buf) - 1); ident_buf[sizeof(ident_buf) - 1] = '\0';
    strncpy(model_buf, ac.model.c_str(), sizeof(model_buf) - 1); model_buf[sizeof(model_buf) - 1] = '\0';
    strncpy(type_buf, ac.type.c_str(), sizeof(type_buf) - 1); type_buf[sizeof(type_buf) - 1] = '\0';
    strncpy(manuf_buf, ac.manufacturer.c_str(), sizeof(manuf_buf) - 1); manuf_buf[sizeof(manuf_buf) - 1] = '\0';
    strncpy(country_buf, ac.country.c_str(), sizeof(country_buf) - 1); country_buf[sizeof(country_buf) - 1] = '\0';

    bind[0].buffer_type = MYSQL_TYPE_STRING; bind[0].buffer = ident_buf; bind[0].buffer_length = strlen(ident_buf);
    bind[1].buffer_type = MYSQL_TYPE_STRING; bind[1].buffer = model_buf; bind[1].buffer_length = strlen(model_buf);
    bind[2].buffer_type = MYSQL_TYPE_STRING; bind[2].buffer = type_buf; bind[2].buffer_length = strlen(type_buf);
    bind[3].buffer_type = MYSQL_TYPE_STRING; bind[3].buffer = manuf_buf; bind[3].buffer_length = strlen(manuf_buf);
    bind[4].buffer_type = MYSQL_TYPE_STRING; bind[4].buffer = country_buf; bind[4].buffer_length = strlen(country_buf);
    bind[5].buffer_type = MYSQL_TYPE_DOUBLE; bind[5].buffer = (char*)&ac.length;
    bind[6].buffer_type = MYSQL_TYPE_DOUBLE; bind[6].buffer = (char*)&ac.wingspan;
    bind[7].buffer_type = MYSQL_TYPE_DOUBLE; bind[7].buffer = (char*)&ac.mtow;

    if (mysql_stmt_bind_param(stmt, bind)) {
        cerr << "Erro ao vincular parâmetros: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt)) {
        cerr << "Erro ao executar statement: " << mysql_stmt_error(stmt) << endl;
    } else {
        cout << "✅ Aeronave inserida com sucesso!" << endl;
    }

    mysql_stmt_close(stmt);
}

void list_aircraft(MYSQL* conn) {
    MYSQL_STMT *stmt;
    MYSQL_BIND result[9]; // 9 campos: id + 8 campos
    aircraft ac;

    stmt = mysql_stmt_init(conn);
    if (!stmt) {
        cerr << "Erro ao inicializar statement!" << endl;
        return;
    }

    const char* query = "SELECT id, unique_ident, model, type, manufacturer, country_origin, length, wingspan, mtow FROM aircraft";
    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        cerr << "Erro ao preparar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    char ident_buf[255], model_buf[255], type_buf[100], manuf_buf[255], country_buf[255];
    unsigned long ident_len = 0, model_len = 0, type_len = 0, manuf_len = 0, country_len = 0;
    bool id_is_null = false, length_is_null = false, wingspan_is_null = false, mtow_is_null = false;

    memset(ident_buf, 0, sizeof(ident_buf));
    memset(model_buf, 0, sizeof(model_buf));
    memset(type_buf, 0, sizeof(type_buf));
    memset(manuf_buf, 0, sizeof(manuf_buf));
    memset(country_buf, 0, sizeof(country_buf));

    memset(result, 0, sizeof(result));
    result[0].buffer_type = MYSQL_TYPE_LONG; result[0].buffer = (char*)&ac.id; result[0].is_null = &id_is_null;

    result[1].buffer_type = MYSQL_TYPE_STRING; result[1].buffer = ident_buf; result[1].buffer_length = sizeof(ident_buf); result[1].length = &ident_len;
    result[2].buffer_type = MYSQL_TYPE_STRING; result[2].buffer = model_buf; result[2].buffer_length = sizeof(model_buf); result[2].length = &model_len;
    result[3].buffer_type = MYSQL_TYPE_STRING; result[3].buffer = type_buf; result[3].buffer_length = sizeof(type_buf); result[3].length = &type_len;
    result[4].buffer_type = MYSQL_TYPE_STRING; result[4].buffer = manuf_buf; result[4].buffer_length = sizeof(manuf_buf); result[4].length = &manuf_len;
    result[5].buffer_type = MYSQL_TYPE_STRING; result[5].buffer = country_buf; result[5].buffer_length = sizeof(country_buf); result[5].length = &country_len;

    result[6].buffer_type = MYSQL_TYPE_DOUBLE; result[6].buffer = (char*)&ac.length; result[6].is_null = &length_is_null;
    result[7].buffer_type = MYSQL_TYPE_DOUBLE; result[7].buffer = (char*)&ac.wingspan; result[7].is_null = &wingspan_is_null;
    result[8].buffer_type = MYSQL_TYPE_DOUBLE; result[8].buffer = (char*)&ac.mtow; result[8].is_null = &mtow_is_null;

    if (mysql_stmt_bind_result(stmt, result)) {
        cerr << "Erro ao vincular resultados: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt)) {
        cerr << "Erro ao executar statement: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    cout << "\n📋 Lista de aeronaves cadastradas:\n";
    cout << "-------------------------------------------------------------\n";

    int fetch_status;
    bool any = false;
    while ((fetch_status = mysql_stmt_fetch(stmt)) == 0) {
        any = true;
        cout << "Identificador único: " << string(ident_buf, ident_len) << endl;
        cout << "Modelo: " << string(model_buf, model_len) << endl;
        cout << "Tipo: " << string(type_buf, type_len) << endl;
        cout << "Fabricante: " << string(manuf_buf, manuf_len) << endl;
        cout << "Origem: " << string(country_buf, country_len) << endl;
        cout << "Comprimento: " << ac.length << " m" << endl;
        cout << "Envergadura: " << ac.wingspan << " m" << endl;
        cout << "MTOW: " << ac.mtow << " kg" << endl;
        cout << "-------------------------------------------------------------\n";
    }

    if (fetch_status != MYSQL_NO_DATA && fetch_status != 0) {
        cerr << "Erro ao buscar resultados (status=" << fetch_status << "): " << mysql_stmt_error(stmt) << endl;
    } else if (!any) {
        cout << "Nenhuma aeronave encontrada." << endl;
    }

    mysql_stmt_close(stmt);
}