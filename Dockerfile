FROM gcc:12.2.0

# Установка зависимостей
RUN apt-get update && apt-get install -y \
    doxygen \
    graphviz \
    make \
    && rm -rf /var/lib/apt/lists/*

# Рабочая директория
WORKDIR /app

# Копирование исходников
COPY . .

# Сборка приложения
RUN make all

# Генерация документации
RUN make doc

# Точка входа - запуск тестов
CMD ["./build/test_app"]