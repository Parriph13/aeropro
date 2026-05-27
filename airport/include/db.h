#pragma once

#include <mysql/mysql.h>//conector mysql
#include <iostream>
#include <string>
#include <cstdlib>

namespace db {

    inline const char* getEnvOrDefault(const char* name, const char* fallback) {
        const char* value = std::getenv(name);
        return (value && value[0] != '\0') ? value : fallback;
    }

    // Função para conectar ao banco
    inline MYSQL* conectar() {
        const char* HOST = getEnvOrDefault("DB_HOST", "localhost");
        const char* USER = getEnvOrDefault("DB_USER", "root");
        const char* PASSWORD = getEnvOrDefault("DB_PASSWORD", "6384");
        const char* DATABASE = getEnvOrDefault("DB_DATABASE", "airport");

        MYSQL* conn = mysql_init(nullptr);
        if (!conn) {
            std::cerr << "Erro ao inicializar conexão MySQL.\n";
            return nullptr;
        }

        if (!mysql_real_connect(conn, HOST, USER, PASSWORD, DATABASE, 0, nullptr, 0)) {
            std::cerr << "Erro ao conectar ao banco de dados: " 
                      << mysql_error(conn) << std::endl;
            mysql_close(conn);
            return nullptr;
        }

        return conn;
    }

    // Função para fechar conexão
    inline void desconectar(MYSQL* conn) {
        if (conn) {
            mysql_close(conn);
        }
    }

}