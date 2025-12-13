name: CI/CD для kubsh

on: [push, pull_request]

jobs:
  проверка:
    runs-on: ubuntu-latest
    
    steps:
    # ШАГ 0: Получаем код
    - name: Checkout code
      uses: actions/checkout@v3
    
    # ШАГ 1: Установка зависимостей
    - name: Установка зависимостей
      run: |
        sudo apt-get update
        sudo apt-get install -y build-essential libreadline-dev dpkg-dev
    
    # ШАГ 2: Сборка (первый обязательный шаг)
    - name: Сборка kubsh
      run: make build
    
    # ШАГ 3: Проверки (второй обязательный шаг)
    - name: Запуск проверок
      run: |
        chmod +x tests/check.sh
        ./tests/check.sh
    
    # ШАГ 4: Сборка DEB пакета
    - name: Создание DEB пакета
      run: make deb
    
    # ШАГ 5: Показываем результат
    - name: Результаты
      run: |
        echo "=== Результаты сборки ==="
        ls -lh kubsh*
        echo ""
        echo "DEB пакет:"
        ls -la *.deb
