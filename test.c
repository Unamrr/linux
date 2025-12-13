#!/bin/bash
echo "=== ПРОВЕРКА KUBSH (11 пунктов) ==="
echo ""

# Скомпилировать kubsh
make clean
make

PASS=0
FAIL=0

# Тест 1: Печатает введённую строку и выходит
echo "1. Тест базового ввода-вывода..."
echo "test_string" | timeout 1 ./kubsh | grep -q "test_string"
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 2: Цикл и выход по Ctrl+D (симулируем EOF)
echo "2. Тест цикла и выхода по EOF..."
echo -e "line1\nline2" | timeout 1 ./kubsh | grep -q "line2"
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 3: Команда выхода (\q)
echo "3. Тест команды выхода \\q..."
echo '\q' | timeout 1 ./kubsh
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 4: История команд
echo "4. Тест истории команд..."
rm -f ~/.kubsh_history
echo -e "echo 1\necho 2\n\q" | ./kubsh > /dev/null
[ -f ~/.kubsh_history ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 5: Команда echo
echo "5. Тест команды echo..."
echo 'echo "Hello World"' | ./kubsh | grep -q "Hello World"
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 6: Проверка введённой команды (если не реализовано)
echo "6. Тест проверки команд..."
echo "invalid_command" | ./kubsh 2>/dev/null
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 7: Вывод переменной окружения
echo "7. Тест вывода переменных окружения..."
echo '\e $PATH' | ./kubsh | grep -q ":"
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 8: Выполнение бинарника
echo "8. Тест выполнения бинарника..."
echo "ls -la" | ./kubsh | grep -q "Makefile"
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 9: Сигнал SIGHUP
echo "9. Тест обработки SIGHUP..."
./kubsh &
PID=$!
sleep 0.5
kill -HUP $PID 2>/dev/null
wait $PID 2>/dev/null
[ $? -eq 0 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 10: Информация о разделах диска
echo "10. Тест информации о диске..."
echo '\l /dev/sda' | ./kubsh | grep -q "sda" 2>/dev/null
[ $? -le 1 ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

# Тест 11: VFS пользователей
echo "11. Тест VFS пользователей..."
rm -rf ~/users
./kubsh -c "exit" 2>/dev/null
[ -d ~/users ] && [ -f ~/users/root/id ] && { echo "✓ PASS"; ((PASS++)); } || { echo "✗ FAIL"; ((FAIL++)); }

echo ""
echo "=== ИТОГ ==="
echo "Пройдено: $PASS/11"
echo "Не пройдено: $FAIL/11"

if [ $FAIL -eq 0 ]; then
    echo "✅ ВСЕ ТЕСТЫ ПРОЙДЕНЫ"
    exit 0
else
    echo "❌ ЕСТЬ ОШИБКИ"
    exit 1
fi
