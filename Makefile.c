# Makefile для kubsh проекта
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = kubsh
SRC = src/kubsh.c src/vfs.c
OBJ = $(SRC:.c=.o)

# 1. Компиляция из исходников
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 2. Запуск kubsh
run: $(TARGET)
	./$(TARGET)

# 3. Сборка deb-пакета
deb: $(TARGET)
	@echo "Сборка DEB пакета..."
	mkdir -p kubsh-package/DEBIAN
	mkdir -p kubsh-package/usr/local/bin
	
	# Файл control для DEB пакета
	cat > kubsh-package/DEBIAN/control << EOF
Package: kubsh
Version: 1.0
Section: utils
Priority: optional
Architecture: amd64
Maintainer: Student <student@university.edu>
Description: Custom shell implementation
 Kubsh - custom shell with VFS support
EOF
	
	cp $(TARGET) kubsh-package/usr/local/bin/
	dpkg-deb --build kubsh-package
	mv kubsh-package.deb kubsh_1.0_amd64.deb
	@echo "✅ DEB пакет создан: kubsh_1.0_amd64.deb"

# Проверка компиляции
check: $(TARGET)
	@echo "✅ Компиляция успешна"

# Очистка
clean:
	rm -f $(TARGET) $(OBJ) kubsh_*.deb
	rm -rf kubsh-package

.PHONY: all run deb check clean

	//
ll: build run

build: kubsh.c
        gcc kubsh.c -l readline -o kubsh && ./kubsh

run: kubsh
        sudo ./kubsh
clean:
        rm kubsh

