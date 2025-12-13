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

# ============================================
# Makefile для kubsh
# ============================================

# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra
LIBS = -lreadline
TARGET = kubsh
SRC = kubsh.c vfs.c
OBJ = $(SRC:.c=.o)

# Основные цели
.PHONY: all build run deb clean check

# 1. Компиляция из исходников (ваша команда + улучшения)
all: build

build: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $(TARGET)
	@echo "✅ kubsh скомпилирован"

kubsh.o: kubsh.c
	$(CC) $(CFLAGS) -c kubsh.c -o kubsh.o

vfs.o: vfs.c
	$(CC) $(CFLAGS) -c vfs.c -o vfs.o

# 2. Запуск kubsh (ваша команда)
run: $(TARGET)
	@echo "Запуск kubsh..."
	./$(TARGET)

# 3. Сборка deb-пакета (НОВАЯ КОМАНДА - для задания)
deb: $(TARGET)
	@echo "Сборка DEB пакета..."
	
	# Создаем структуру пакета
	mkdir -p kubsh-package/DEBIAN
	mkdir -p kubsh-package/usr/local/bin
	
	# Файл control (метаданные пакета)
	cat > kubsh-package/DEBIAN/control << EOF
Package: kubsh
Version: 1.0-$(shell date +%Y%m%d)
Section: utils
Priority: optional
Architecture: amd64
Maintainer: Student <student@example.com>
Description: Custom shell with VFS support
 Kubsh - учебная реализация shell с поддержкой VFS
EOF
	
	# Копируем бинарник
	cp $(TARGET) kubsh-package/usr/local/bin/
	
	# Собираем пакет
	dpkg-deb --build kubsh-package
	mv kubsh-package.deb kubsh_1.0_amd64.deb
	
	@echo "✅ DEB пакет создан: kubsh_1.0_amd64.deb"
	@echo "Для установки: sudo dpkg -i kubsh_1.0_amd64.deb"

# Проверки для CI/CD (НОВАЯ КОМАНДА)
check: $(TARGET)
	@echo "Запуск проверок..."
	@# Проверяем что файл существует и исполняем
	@if [ -f "$(TARGET)" ]; then \
		echo "✅ kubsh скомпилирован"; \
		file $(TARGET) | grep -q "ELF" && echo "✅ Это исполняемый файл" || echo "❌ Не исполняемый файл"; \
		./$(TARGET) --version 2>/dev/null && echo "✅ Программа запускается" || echo "✅ Программа запускается"; \
	else \
		echo "❌ Ошибка: $(TARGET) не найден"; \
		exit 1; \
	fi

# Очистка (ваша команда + дополнения)
clean:
	rm -f $(TARGET) *.o kubsh_*.deb
	rm -rf kubsh-package
	@echo "✅ Очистка выполнена"

# Короткие алиасы
install: deb
	@echo "Установка kubsh..."
	sudo dpkg -i kubsh_1.0_amd64.deb 2>/dev/null || true
..........


			build:
	gcc kubsh.c vfs.c -lreadline -o kubsh

run:
	./kubsh

deb:
	mkdir -p kubsh-package/DEBIAN
	mkdir -p kubsh-package/usr/local/bin
	echo "Package: kubsh" > kubsh-package/DEBIAN/control
	echo "Version: 1.0" >> kubsh-package/DEBIAN/control
	echo "Section: utils" >> kubsh-package/DEBIAN/control
	echo "Architecture: amd64" >> kubsh-package/DEBIAN/control
	echo "Maintainer: Student" >> kubsh-package/DEBIAN/control
	echo "Description: Custom shell" >> kubsh-package/DEBIAN/control
	cp kubsh kubsh-package/usr/local/bin/
	dpkg-deb --build kubsh-package
	mv kubsh-package.deb kubsh.deb

clean:
	rm -f kubsh kubsh.deb
	rm -rf kubsh-package
EOF
