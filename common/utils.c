#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

// Yorumları ve boşlukları temizleyen fonksiyon
void clean_line(char *line)
{
    char *comment = strstr(line, "//");
    if (comment != NULL)
    {
        *comment = '\0';
    }
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' || isspace(line[len - 1])))
    {
        line[len - 1] = '\0';
        len--;
    }
}

// Thread'i listemizde bulan veya yoksa yeni oluşturan fonksiyon
int get_or_create_thread(Config *config, const char *id)
{
    for (int i = 0; i < config->thread_count; i++)
    {
        if (strcmp(config->threads[i].id, id) == 0)
        {
            return i;
        }
    }
    int new_idx = config->thread_count++;
    strcpy(config->threads[new_idx].id, id);
    config->threads[new_idx].type = id[0]; // P mi C mi olduğunu baş harfinden anlıyoruz
    config->threads[new_idx].source_buffer = '\0';
    config->threads[new_idx].dest_buffer = '\0';
    config->threads[new_idx].interval = 0;
    return new_idx;
}

// Config dosyasını okuyan ana fonksiyon
Config parse_config(const char *filename)
{
    Config config = {0};
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        perror("Config dosyasi acilamadi");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file))
    {
        clean_line(line);
        if (strlen(line) == 0)
            continue;

        if (strncmp(line, "A[", 2) == 0)
            sscanf(line, "A[%d]", &config.buffer_A_size);
        else if (strncmp(line, "B[", 2) == 0)
            sscanf(line, "B[%d]", &config.buffer_B_size);
        else if (strncmp(line, "t:", 2) == 0)
            sscanf(line, "t:%d", &config.runtime);

        // P1>A, A>C1, B>C3>A gibi bağlantıları okuduğumuz yer
        else if (strchr(line, '>') != NULL)
        {
            char id[10] = {0};
            char buf1 = '\0', buf2 = '\0';

            // En zorlusu: B>C3>A (Hem okur hem yazar)
            if (sscanf(line, "%c>%[^>]>%c", &buf1, id, &buf2) == 3)
            {
                int idx = get_or_create_thread(&config, id);
                config.threads[idx].source_buffer = buf1;
                config.threads[idx].dest_buffer = buf2;
            }
            // P1>A durumu (Sadece yazar)
            else if (line[0] == 'P')
            {
                sscanf(line, "%[^>]>%c", id, &buf1);
                int idx = get_or_create_thread(&config, id);
                config.threads[idx].dest_buffer = buf1;
            }
            // A>C1 durumu (Sadece okur)
            else
            {
                sscanf(line, "%c>%s", &buf1, id);
                int idx = get_or_create_thread(&config, id);
                config.threads[idx].source_buffer = buf1;
            }
        }
        // P1:2, C2:3 gibi hız (interval) ayarlarını okuduğumuz yer
        else if (strchr(line, ':') != NULL)
        {
            char id[10] = {0};
            int interval = 0;
            if (sscanf(line, "%[^:]:%d", id, &interval) == 2)
            {
                int idx = get_or_create_thread(&config, id);
                config.threads[idx].interval = interval;
            }
        }
    }

    fclose(file);
    return config;
}

// Tamponu (Buffer) hafızada oluşturur ve kilitleri (Mutex/Semaphore) kurar
void init_buffer(BoundedBuffer *buffer, int size, char name)
{
    buffer->data = (int *)malloc(size * sizeof(int));
    buffer->size = size;
    buffer->count = 0;
    buffer->in = 0;
    buffer->out = 0;
    buffer->name = name;

    // Senkronizasyon kilitlerini başlatıyoruz
    pthread_mutex_init(&buffer->mutex, NULL);
    sem_init(&buffer->empty, 0, size); // Başlangıçta tüm yerler BOŞ (empty)
    sem_init(&buffer->full, 0, 0);     // Başlangıçta hiç DOLU (full) yer yok
}

// Program bittiğinde hafızayı temizler
void free_buffer(BoundedBuffer *buffer)
{
    free(buffer->data);
    pthread_mutex_destroy(&buffer->mutex);
    sem_destroy(&buffer->empty);
    sem_destroy(&buffer->full);
}