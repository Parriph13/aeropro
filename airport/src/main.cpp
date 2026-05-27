#include <iostream>
#include <mysql/mysql.h>
#include <string>
#include <limits>
#include "../include/aircraft.h"
#include "../include/airport_St.h"
#include "../include/db.h"

using namespace std;

int main() {
    // Conectar usando a função do namespace db
    MYSQL* conn = db::conectar();
    if (!conn) {
        cerr << "❌ Não foi possível conectar ao banco de dados." << endl;
        return 1;
    }

    cout << "Conexão estabelecida com sucesso.\n";
    cout << "(Use variáveis de ambiente DB_HOST, DB_USER, DB_PASSWORD, DB_DATABASE para mudar as credenciais.)\n";

    int opcao;
    do {
        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1 - Cadastrar Aeroporto\n";
        cout << "2 - Listar Aeroportos\n";
        cout << "3 - Cadastrar Aeronave\n";
        cout << "4 - Listar Aeronaves\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opção: ";
        
        if (!(cin >> opcao)) { // valida entrada numérica
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada inválida. Digite um número.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpar buffer

        switch (opcao) {
            case 1: {
                airport_St ap = cad_airport();
                insert_airport(conn, ap);
                break;
            }
            case 2: {
                list_airports(conn);
                break;
            }
            case 3: {
                aircraft ac = cad_aircraft();
                insert_aircraft(conn, ac);
                break;
            }
            case 4: {
                list_aircraft(conn);
                break;
            }
            case 0: {
                cout << "Saindo..." << endl;
                break;
            }
            default: {
                cout << "Opção inválida. Tente novamente." << endl;
                break;
            }
        }
    } while (opcao != 0);

    // Fechar conexão corretamente
    db::desconectar(conn);
    return 0;
}