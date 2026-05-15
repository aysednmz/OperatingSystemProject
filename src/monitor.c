#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../common/utils.h"

extern BoundedBuffer buffer_A;
extern BoundedBuffer buffer_B;

// Deadlock tespiti yapacak dedektif iş parçacığı
void *monitor_routine(void *arg)
{
    int prev_A_in = -1, prev_A_out = -1;
    int prev_B_in = -1, prev_B_out = -1;
    int stuck_count = 0;

    // Sistem kapanana kadar arka planda sürekli izleme yapacak
    while (1)
    {
        sleep(2); // Her 2 saniyede bir uyanıp kontrol et

        // Tamponların o anki durumunu (üretim ve tüketim indekslerini) kopyala
        int cur_A_in = buffer_A.in;
        int cur_A_out = buffer_A.out;
        int cur_B_in = buffer_B.in;
        int cur_B_out = buffer_B.out;

        // Eğer indeksler bir önceki kontrolle birebir aynıysa (sistem durmuşsa)
        if (cur_A_in == prev_A_in && cur_A_out == prev_A_out &&
            cur_B_in == prev_B_in && cur_B_out == prev_B_out)
        {
            stuck_count++;
        }
        else
        {
            stuck_count = 0; // En ufak bir hareket varsa sayacı sıfırla
        }

        // Eğer peş peşe 2 kez (toplam 4 saniye) hiçbir hareket yoksa, deadlock vardır!
        if (stuck_count >= 2)
        {
            printf("\n========================================================\n");
            printf("[!!! DIKKAT !!!] DEADLOCK (KILITLENME) TESPIT EDILDI!\n");
            printf("Sistemdeki tum threadler bloke oldu veya birbirini bekliyor.\n");
            printf("========================================================\n\n");
            break; // Kilitlenmeyi yakaladık, dedektifin işi bitti.
        }

        // Bir sonraki kontrol için mevcut durumu kaydet
        prev_A_in = cur_A_in;
        prev_A_out = cur_A_out;
        prev_B_in = cur_B_in;
        prev_B_out = cur_B_out;
    }

    return NULL;
}