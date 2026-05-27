# Nome do executável
TARGET = software

# Compilador
CXX = g++

# Flags de compilação
CXXFLAGS = -Wall -std=c++17

# Bibliotecas
LIBS = -lmysqlclient

# Diretórios
SRC_DIR = .
INC_DIR = ../include

# Arquivos fonte
SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/aircraft.cpp \
       $(SRC_DIR)/airport_St.cpp

# Arquivos objeto
OBJS = $(SRCS:.cpp=.o)

# Regra principal
all: $(TARGET)

# Linkagem
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -o $@ $^ $(LIBS)

# Compilação individual
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

# Limpeza
clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

