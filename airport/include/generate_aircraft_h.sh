#!/bin/bash

# Diretório de origem dos arquivos .cpp
SOURCE_DIR="include"

# Diretório de destino dos headers
HEADER_DIR="include"

# Lista de tipos e modificadores que queremos capturar
TYPES='(static|inline|const)?[[:space:]]*(void|int|bool|float|double|char|aircraft|std::string)'

# Função para gerar header de um arquivo .cpp
gerar_header() {
    local source_file="$1"
    local base_name
    base_name=$(basename "$source_file" .cpp)
    local header_file="$HEADER_DIR/$base_name.h"

    echo "🔧 Gerando header para: $source_file → $header_file"

    echo "#ifndef ${base_name^^}_H" > "$header_file"
    echo "#define ${base_name^^}_H" >> "$header_file"
    echo "" >> "$header_file"
    echo "#include <mysql/mysql.h>" >> "$header_file"
    echo "#include <string>" >> "$header_file"
    echo "" >> "$header_file"

    # Extrai structs
    awk '/struct [a-zA-Z_]+[[:space:]]*\{/,/\};/' "$source_file" >> "$header_file"
    echo "" >> "$header_file"

    # Extrai assinaturas de funções
    grep -E "^${TYPES}[[:space:]]+[a-zA-Z_][a-zA-Z0-9_]*[[:space:]]*\([^)]*\)[[:space:]]*(const)?[[:space:]]*(\{|$)" "$source_file" \
        | sed 's/{.*$/;/' \
        | sed 's/$/;/' \
        | sort | uniq >> "$header_file"

    echo "" >> "$header_file"
    echo "#endif // ${base_name^^}_H" >> "$header_file"

    echo "✅ Header gerado: $header_file"
}

# Varre todos os arquivos .cpp no diretório de origem
for file in "$SOURCE_DIR"/*.cpp; do
    [ -f "$file" ] && gerar_header "$file"
done