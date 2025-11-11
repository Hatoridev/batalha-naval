# ============================================================
# ARQUIVO: Makefile
# OBJETIVO:
#   Compilar automaticamente os três programas em C.
# USO:
#   make all     → compila tudo
#   make clean   → remove executáveis
# ============================================================

# "all" é a tarefa principal (meta) que compila todos
all: novato aventureiro mestre

# Compila o nível Novato
novato: nivel_novato.c
	clang -o nivel_novato nivel_novato.c

# Compila o nível Aventureiro
aventureiro: nivel_aventureiro.c
	clang -o nivel_aventureiro nivel_aventureiro.c

# Compila o nível Mestre
mestre: nivel_mestre.c
	clang -o nivel_mestre nivel_mestre.c

# Limpa os executáveis (opcional)
clean:
	rm -f nivel_novato nivel_aventureiro nivel_mestre

