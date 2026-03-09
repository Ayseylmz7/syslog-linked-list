//  main.c
//  syslog_linked_list
//  Created by Ayşe Yılmaz on 9.03.2026.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Struct: LogNode
 * Amacı: Linux Syslog günlüklerini tek yönlü bağlı liste (singly linked list)
 * veri yapısında tutmak için tasarlanmış düğüm (node) yapısıdır.
 */
struct LogNode {
    char log[256];          // Syslog dosyasından okunan her bir satırı tutan dizi.
    struct LogNode* next;   // Bağlı listedeki bir sonraki log kaydına işaret eden pointer.
};

/*
 * Fonksiyon: addLog
 * Amacı: Yeni okunan bir syslog kaydını bağlı listenin sonuna ekler.
 * Optimizasyon: 'tail' (kuyruk) işaretçisi ile O(1) karmaşıklığında hızlı ekleme yapar.
 */
void addLog(struct LogNode** head, struct LogNode** tail, char* logText) {
    
    struct LogNode* newNode = (struct LogNode*)malloc(sizeof(struct LogNode));
    if (newNode == NULL) {
        printf("Bellek tahsis hatasi!\n");
        return;
    }

    strcpy(newNode->log, logText);
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        *tail = newNode;
    }
    else {
        (*tail)->next = newNode;
        *tail = newNode;
    }
}

/*
 * Fonksiyon: printLogs
 * Amacı: Bağlı liste üzerinde gezinerek tüm kayıtları ekrana yazdırır.
 */
void printLogs(struct LogNode* head) {
    struct LogNode* temp = head;
    while (temp != NULL) {
        printf("%s", temp->log);
        temp = temp->next;
    }
}

/*
 * Fonksiyon: freeLogs
 * Amacı: Program bitmeden önce malloc ile ayrılan bellekleri temizler (Memory Leak önler).
 */
void freeLogs(struct LogNode* head) {
    struct LogNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/*
 * Fonksiyon: testDosyasiOlustur
 * Amacı: Xcode'un dosya yolu bulma sorununu çözmek için, program çalıştığında
 * otomatik olarak örnek bir 'logs.txt' dosyası oluşturur.
 */
void testDosyasiOlustur() {
    FILE *testFile = fopen("logs.txt", "w");
    if (testFile != NULL) {
        fprintf(testFile, "Mar  9 14:22:01 macbook systemd[1]: Started System Logging Service.\n");
        fprintf(testFile, "Mar  9 14:22:05 macbook kernel: [    0.000000] Linux version 5.15.0\n");
        fprintf(testFile, "Mar  9 14:23:10 macbook sshd[4521]: Accepted password for root.\n");
        fprintf(testFile, "Mar  9 14:25:00 macbook sudo: ayse : TTY=pts/0 ; COMMAND=/bin/cat /var/log/syslog\n");
        fclose(testFile);
    }
}

int main(int argc, const char * argv[]) {
    
    // 1. ADIM: Dosya bulamama hatasını önlemek için örnek dosyamızı otomatik oluşturuyoruz.
    testDosyasiOlustur();

    FILE *file;
    char line[256];

    struct LogNode* head = NULL;
    struct LogNode* tail = NULL;

    // 2. ADIM: Oluşturduğumuz dosyayı okuma (read) modunda açıyoruz.
    file = fopen("logs.txt", "r");
    
    if (file == NULL) {
        printf("Log dosyasi acilamadi.\n");
        return 1;
    }

    // 3. ADIM: Dosyayı satır satır okuyup bağlı listeye (linked list) ekliyoruz.
    while (fgets(line, sizeof(line), file)) {
        addLog(&head, &tail, line);
    }

    fclose(file);

    printf("--- Sistemde Bulunan Syslog Kayitlari ---\n\n");

    // 4. ADIM: Listeyi ekrana yazdırıyoruz.
    printLogs(head);

    // 5. ADIM: Belleği temizliyoruz.
    freeLogs(head);

    return 0;
}
