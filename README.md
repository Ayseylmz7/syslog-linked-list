# syslog-linked-list
Linux Syslog kayıtlarını C dilinde tek yönlü bağlı liste(singly linke list) ile işleyen proje.

Bu proje Linux sistem günlüklerini (syslog) C programlama dili kullanarak bağlı liste (linked list) veri yapısı ile saklayan basit bir uygulamadır. Projede syslog kayıtları bir dosyadan okunur ve her kayıt linked list veri yapısında bir node olarak tutulur.

## Syslog Nedir?

Syslog, Linux ve Unix tabanlı işletim sistemlerinde sistemde meydana gelen olayların kaydedildiği günlük kayıtlarıdır. Sistem hataları, kullanıcı girişleri, servis başlatmaları ve sistem aktiviteleri gibi bilgiler bu loglarda tutulur. Bu kayıtlar sistem yöneticilerinin sistemi takip etmesini ve oluşan hataları tespit etmesini sağlar.

## Linked List Nedir?

Linked list yani bağlı liste, veri yapıları içerisinde dinamik bir yapıya sahip olan bir veri yapısıdır. Linked list node adı verilen elemanlardan oluşur. Her node iki bölüm içerir: biri veriyi tutar, diğeri ise bir sonraki node'un adresini gösteren pointerdır. Bu sayede node'lar birbirine bağlanarak bir liste oluşturur.

## Neden Linked List Kullanıldı?

Syslog kayıtları sistem çalıştıkça sürekli olarak artan bir veri yapısına sahiptir. Linked list veri yapısı dinamik olduğu için yeni kayıtların eklenmesi kolaydır ve sabit boyutlu dizilerde olduğu gibi bellek sınırlaması oluşturmaz. Bu nedenle syslog gibi sürekli büyüyen veriler için uygun bir veri yapısıdır.

## Programın Çalışma Mantığı

Program çalıştırıldığında logs.txt dosyası okunur. Dosyada bulunan her satır bir syslog kaydı olarak kabul edilir. Okunan her kayıt linked list veri yapısına yeni bir node olarak eklenir. Daha sonra linked list içerisindeki tüm kayıtlar ekrana yazdırılır.

## Programın Çalıştırılması

Programı çalıştırmak için aşağıdaki adımlar izlenir.

1.⁠ ⁠Proje klasörüne gidilir
2.⁠ ⁠Kod gcc derleyicisi ile derlenir
3.⁠ ⁠Program çalıştırılır

gcc main.c  
./a.out

Program çalıştırıldığında logs.txt dosyasındaki syslog kayıtları linked list veri yapısına eklenir ve ekrana yazdırılır.

## Kullanılan Teknolojiler

•⁠  ⁠C Programming Language
•⁠  ⁠Linked List Data Structure
•⁠  ⁠GCC Compiler

## Proje Dosya Yapısı

syslog-linked-list  
│  
├── main.c  
├── logs.txt  
└── README.md



