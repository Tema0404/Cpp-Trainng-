FROM dalogik/qt-docker:qt6.10.3-linux64-gcc

WORKDIR /src
COPY . .

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build --parallel $(nproc)

# Перенос бинарника в чистую папку
RUN mkdir /app && cp /src/build/ServiceTests /app/
RUN mkdir /app/seed && cp /src/seed/dbTests.db /app/seed/

WORKDIR /app
ENV DB_PATH=/data/dbTests.db
EXPOSE 8073

CMD ["sh", "-c", "mkdir -p /data && [ -f $DB_PATH ] || cp /app/seed/dbTests.db $DB_PATH; exec ./ServiceTests"]
