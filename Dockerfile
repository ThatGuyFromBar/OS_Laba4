FROM ubuntu:22.04

# Устанавливаем необходимые пакеты
RUN apt-get update && apt-get install -y \
    gcc \
    make \
    vim \
    strace \
    && rm -rf /var/lib/apt/lists/*

# Создаем рабочую директорию
WORKDIR /lab4

# Копируем исходные файлы
COPY . .

# Компилируем программы
RUN make

# Запускаем баш
CMD ["/bin/bash"]