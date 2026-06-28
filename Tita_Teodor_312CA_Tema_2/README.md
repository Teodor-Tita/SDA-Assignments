# Titlul proiectului - Sistem simplificat de indexare a fisierelor

### Tita Teodor 312CA - README 2026
### Tema 2 - Structuri de date si algoritmi

## Descrierea scurta a temei

Aceasta tema abordeaza implementarea unui sistem de organizare al datelor, mai precis un sistem de fisiere, in care trebuie rezolvate mai multe operatii ce manipuleaza gestionarea acestui sistem de indexare. 

## Cerintele principale ale temei sunt:

-**ADD** -> Adauga un nou fisier in sistem
-**DEL** -> Sterge un fisier din sistem
-**ADDKW** -> Adauga un cuvant-cheie la un fisier din sistem
-**DELKW** -> Sterge un cuvant-cheie dintr-un fisier din sistem
-**FIND** -> Primind un cuvant-cheie, va cauta fisierele care contin acel cuvant
-**TOPK** -> Primind un cuvant-cheie si o valoare k, trebuie sa determine cele mai relevante k fisiere asociate acelui cuvant
-**PRINT** -> Afiseaza toate cuvintele-cheie din arbore, in ordine lexicografica
-**PREFIX** (Bonus) -> Primind un prefix, sa se determine fisierele care contin cel putin un cuvant-cheie ce incepe cu prefixul respectiv

## Prezentarea temei

In primul rand, mi-am impartit tema in mai multe fisiere:

-main.c -> contine functia main
-operations.c -> contine functiile cu cerintele temei de implementare
-heap_functions.c -> contine functiile de heap, care sunt preluate initial din laborator, iar ulterior adaptate pentru cerintele temei
-list_functions.c -> contine functiile de liste, preluate de la prima tema la SDA, iar apoi, la fel, au fost modificate ca sa se plieze pe cerinta temei noi
-trie_functions.c -> contine functiile de trie, acestea au avut ideile si scheletul din laboratorul de trie, insa au fost cele mai schimbate dintre toate celelalte functii

## Prezentarea in detaliu la fiecare sectiune a temei

-main.c

    In principal ce am facut aici a fost sa creez lista de fisiere si trie-ul, unde apoi am deschis fisierele de input si apoi cele de output unde apoi am verificat fisierul de intrare si ce contine, am citit mai intai cate comenzi are, deoarece asta era primul lucru din fisier, iar apoi am verificat fiecare linie in parte ce operatie doreste sa aplice, iar la ADD si DEL ca sa nu se confunde cu ADDKW si DELKW, am mai adaugat lungimea cuvantului, apoi urmeaza sectiunea de free si inchidere a fisierelor de input si output.

-operations.c

    In aceasta sectiune vine tema propriu-zisa unde se manipuleaza in special trie-ul si listele de fisiere, iar la operatia TOPK se mai adauga si ideea de heap.

    ADD -> 
    
    Mai intai, incep cu programarea defensiva, verific daca sunt goale, apoi imi aloc memorie pentru noul fisier si un buffer pentru id-ul fisierului pe care il voi citi, iar dupa aceea imi citesc datele care se afla in fisierul input pentru acest fisier pe care il voi adauga ulterior listei de fisiere. 
    
    Apoi verific daca mai exista deja un fisier care sa aiba acest id pe care l-am citit eu, daca exita, printeaza mesajul corespunzator, cum s-a cerut in tema si urmeaza sa ma duc pana la finalul liniei din fisier ca sa fie plasat bine cursorul pentru urmatoarele operatii, iar apoi dau free ca sa nu am memory leaks.

    Dupa aceea, imi creez o valoare "o" pe care o voi folosi pentru verificarea daca sunt duplicate sau nu si de asemenea atunci cand nu este duplicata ca index pentru a plasa cuvintele citite in temp, se face o copie de asemenea pentru a reusi sa salvez cuvintele-cheie si dupa aceea introduc aceste cuvinte cheie pe trie. Dupa aceasta verificare, acel pointer pe care il facusem inainte va salva numarul adevarat dupa verificarea duplicatelor al cuvintelor-cheie. Apoi se adauga in lista de fisiere noul fisier si dupa se printeaza mesajul de succes si eliberarea memoriei. 

    DEL -> 

    Inceputul e similar cu cel de la ADD, imi creez un buffer de unde citesc id-ul fisierului, dupa aceea, la fel, aflu daca mai exista un fisier cu acelasi id sau nu, dar de data asta, trebuie sa existe, pentru ca il voi sterge, asa ca mesajul meu in caz contrar trebuie sa fie "NOT FOUND" si dupa aceea sa eliberez memoria corespunzator.

    Dupa aceea vreau sa elimin fiecare cuvant cheie din trie, asa ca asta fac, doar ca trebuie sa tin cont si de eliberarea memoriei.

    Apoi trebuie sa elimin si din lista de fisiere, insa ca sa aflu unde se afla, fac acest while in care aflu indexul la care se afla fisierul, iar apoi il elimin cu dll_remove_nth_node. Ulterior se marcheaza outputul cu succes si se mai si elibereaza memoria.

    ADDKW ->

    In aceasta functie citesc, la fel ca la celelalte doua functii id ul unui fisier, dar de data asta urmeaza sa adaug la el un cuvant cheie, pentru care voi crea tot un buffer din care voi citi cuvantul-cheie propriu-zis. Apoi imi caut fisierul care are acest id, deoarece daca nu am niciunul potrivit, marchez "NOT FOUND", iar dupa aceea eliberez cele doua buffere din memorie si ma opresc, dar daca l-am gasit, voi verifica de asemenea daca acest cuvant-cheie exista deja, verificant cu strcmp, daca il gasesc, eliberez memoria, se opreste cu succes si ma opresc.

    Acum daca trece si aceasta verificare, urmeaza sa-mi maresc spatiul pentru keywords cu realloc, iar apoi imi adaug acest cuvant-cheie cum cere cerinta, iar de asemenea, il mai adaug si in trie, iar la final se elibereaza aceste buffere, iar apoi afisez mesajul de succes. 

    DELKW -> 

    In aceasta operatie codul e similar cu cel de la ADDKW la inceput, deoarece, la fel, creez un buffer pentru citirea id-ului si un buffer pentru citirea unui cuvant-cheie, dar de data aceasta urmeaza sa-l elimin dintr-un fisier.

    Asa ca imi gasesc acel fisier care sa contina id-ul, fac la fel verificarea daca exista un asemenea fisier sau nu, daca nu exista, ma opresc dupa ce afisez "NOT FOUND" si eliberez memoria, in caz contrar mai fac la fel o verificare daca se afla acest cuvant cheie in fisier macar, iar dupa aceea daca nu se afla, se opreste cu succes dupa ce se si elibereaza memoria, iar dupa aceea daca se afla, urmeaza sa i se caute indexul la care se afla, iar apoi se elibereaza memoria pentru el ca sa fie eliminat, iar apoi se reface vectorul cu acel for, dupa aceea, la fel ca la ADDKW, se face realloc, dar de data asta se micsoreaza spatiul, apoi se elimina din trie acel cuvant-cheie, iar apoi se elibereaza memoria si se afiseaza mesajul "OK".

    FIND ->

    Pentru aceasta operatie, incep mai intai cu verificarea fisierelor daca au sau nu cuvinte-cheie, daca nu au, urmeaza sa le elimin pur si simplu.

    Dupa aceea urmeaza sa citesc cuvantul cheie, iar pentru ca aceasta cautare se va face in trie, folosesc functia trie_search, iar daca nu imi gaseste acest nod, imi va afisa "EMPTY" si dupa ce mai eliberez si bufferul se opreste.

    Urmeaza sa imi salvez un nod de start pentru lista de la nodul terminal, iar apoi sa-mi fac un vector de string-uri in care sa salvez id-urile fisierelor, dupa aceea fac bubble sort pentru a reusi sa ordonez lexicografic id-urile. 

    Apoi afisez numarul de fisiere si fiecare fisier in care se gaseste acel cuvant-cheie, apoi un newline si apoi eliberarea memoriei pentru a evita memory leaks.

    TOPK -> 

    In aceasta operatie incep mai intai cu crearea unui buffer pe care il voi folosi ca sa citesc un cuvant-cheie si o variabila pe k pe care la fel, o voi citi.

    Imi caut dupa aceea nodul terminal al acestui cuvant-cheie, daca nu exista, se va afisa "EMPTY" si se va elibera memoria bufferului, daca exista, urmeaza sa parcurg lista de la nodul terminal pentru a salva fisierele in save_files, care e un vector de pointeri file_node_t.
    
    Dupa aceea creez maxheap-ul unde voi insera aceste referinte catre fisiere in acest heap.

    Apoi verific daca k este mai mic decat numarul de fisiere sau daca e numarul de fisiere. Dupa aceea fac file_from_heap ca sa il folosesc pentru a afisa rezultatele, dau pop la cele how_many_files fisiere si dupa le afisez id-urile, dupa aceea se elibereaza memoria.

    PRINT ->

    Aceasta operatie se imparte in doua, in trie_print_helper si operation_print.

    In operation_print -> Incep cu programarea defensiva, dupa aceea cu verificarea marimii trie-ului, daca trebuie afisat "EMPTY" sau nu si dupa aceea un buffer care tine minte caracterele in cursul parcurgerii trie-ului, apoi se apeleaza functia de helper si dupa nu uit de eliberarea memoriei.

    PREFIX ->

    Aceasta operatie e destul de similara cu cea de la print (se parcurge arborele in ambele), dar in acelasi timp diferita, o impart in doua functii, trie_prefix_helper si operation_prefix.

    In operation_prefix -> Incep cu programarea defensiva, dupa aceea imi citesc in bufferul temp prefixul din fisierul de input. Apoi fac un while in care caut indexul nodului al carui caracter este ultimul celui de-al prefixului, verific de asemenea daca exista macar acel pointer pos pe care il caut, daca nu e, se va afisa "EMPTY", asemenea si cu nodul copil, daca nu exista, "EMPTY" si se elibereaza bufferul de unde citisem prefixul. Apoi imi creez un array de pointeri file_node_t pentru a salva fisierele asociate acelui cuvant complet, ma ajut de trie_prefix_helper pentru a prelua referintele, dupa aceea se face verificare cu size daca sunt preluate fisiere sau si apoi se sorteaza cu bubble sort dupa identificator si apoi se respecta formatul de printare din cerinta, iar apoi eliberarea memoriei, bufferului din care citisem si vectorul de pointeri folosit.



-heap_functions.c

    Acest fisier c se imparte in mai multe functii:
    
    -> heap_create, care imi creaza un heap al carui vector e de capacitate 5 si apoi returneaza un pointer la el

    -> file_cmp, o functie care primeste 2 fisiere si returneaza diferenta dintre scoruri daca sunt diferite, iar daca sunt egale va da strcmp pentru a le sorta lexicografic, fiind puse invers fisierele pentru ca e maxheap.

    -> heap_insert_fix, o functie care se ocupa de verificarea respectarii regulii max-heapului, muta elementele in sus pentru reparatia sa 

    -> heap_insert, insereaza un pointer de tip file_node_t in heap

    -> heap_free, o functie care imi elibereaza array-ul si heap-ul in sine

    -> heap_pop_fix, o functie care se ocupa de verificarea respectarii regulii max-heapului, muta elementele in jos pentru reparatia sa 

    -> heap_pop, extrage si returneaza pointerul de tip file_node_t, cel mai de sus

-list_functions.c

    -> dll_create, unde creeaza o lista dublu inlantuita

    -> dll_add_nth_node, unde adauga un nod pe pozitia n in lista de fisiere ceruta

    -> dll_remove_nth_node, unde elimina un nod de pe pozitia n din lista de fisiere ceruta

    -> dll_get_node, returneaza un pointer la un nod care are acelasi id ca id-ul care este dat ca argument, daca nu se gaseste, se returneaza NULL

    -> dll_free, elibereaza memoria pentru lista propusa
-trie_functions.c

    Aici se abordeaza urmatoarele functii:

    -> trie_create_node, se initializeaza un nod nou pentru trie, unde, de asemenea, aloc un vector de copii de 26 de litere.

    -> trie_create, unde se initializeaza arborele multicai de regasire, unde se salveaza cu strcpy alfabetul si de asemenea root este un nod gol

    -> trie_remove_helper, functie folosita pentru recursivitate ca sa elimine pointeri la fisiere ajungandu-se la un cuvant

    -> trie_remove, functie ce elimina din trie un cuvant

    -> trie_free_helper, ajuta la eliberarea descendentilor si la eliberarea listelor de referinte de fisiere si apoi la copii si la nodul in sine dupa

    -> trie_free, programare defensiva + apelarea functiei recusive + eliberarea alfabetului si a pointerului in sine

    -> trie_insert, parcurge arborele caracter cu caracter, creaza si un nou nod daca nu gaseste descendenti, la final se insereaza un nou cuvant, de asemenea, se mai asociaza si fisierul in lista nodului

    -> trie_search_helper, o functie recursiva, facuta sa primeasca o cheie si verifica daca aceasta cheie se afla in trie

    -> trie_search, programare defensiva + returnarea functiei recursive

    -> trie_print_helper

        Incep cu programare defensiva, mai intai verific daca acel nod are end_of_word valoarea 1, adica e la final. Daca e, pun terminatorul de sir in buffer la pozitia de acum si afisez cuvantul impreuna cu numarul de fisiere in care s-a gasit.

        Apoi, imi creez un vector de stringuri save_index in care salvez toate id-urile fisierelor din lista din nodul terminal, iar apoi pentru a respecta ordinea alfabetica, fac Bubble Sort, sunt apoi afisate pe rand, iar dupa dau free la save_index.

        Dupa aceea mai parcurg trie ul, de la 0 la 25, daca voi gasi un copil diferit de NULL pe vreo pozitie, salvez in buffer in pozitia pos caracterul respectiv si dupa apelez recursivitatea cu acel copil, cu pos + 1. Pentru ca for-ul este de la a la z, automat se vor afisa cuvintele-cheie in ordine lexicografica.

    -> trie_prefix_helper

        In aceasta functie, incep mai intai cu verificari daca sunt NULL trie sau curr, dupa aceea verific daca curr a ajuns sa fie nod terminal, daca nu, se reapeleaza pana ajunge,recursiv, deoarece sare in acel for de jos, cand se intampla sa fie nod terminal, mai intai se face o verificare de duplicate, daca exista deja acel fisier in array, trece peste acel cuvant gasit pentru ca inseamna ca deja a fost gasit altul care corespunde cu prefixul, daca nu exista inca fisierul in arr, imi va adauga in array-ul de la operation_prefix aceste fisiere si de asemenea se modifica size ul.



teo@teo-ThinkPad-L14-Gen-1:~/Downloads/tema2-SDA/checker$ ./checker.sh 
Running tests...
gcc -Wall -Wextra -std=c11 -c operations.c -o operations.o
gcc -Wall -Wextra -std=c11 -c trie_functions.c -o trie_functions.o
gcc -Wall -Wextra -std=c11 -c list_functions.c -o list_functions.o
gcc -Wall -Wextra -std=c11 -c main.c -o main.o
gcc -Wall -Wextra -std=c11 -c heap_functions.c -o heap_functions.o
gcc -Wall -Wextra -std=c11 -o search_index operations.o header.h trie_functions.o list_functions.o main.o heap_functions.o
Build succeeded. +5 pts
README found (./README.md) - +5 pts
test01 (1.25 pts) - PASSED
test02 (1.25 pts) - PASSED
test03 (1.25 pts) - PASSED
test04 (1.25 pts) - PASSED
test05 (1.25 pts) - PASSED
test06 (1.25 pts) - PASSED
test07 (1.25 pts) - PASSED
test08 (1.25 pts) - PASSED
test09 (1.25 pts) - PASSED
test10 (1.25 pts) - PASSED
test11 (0.75 pts) - PASSED
test12 (0.75 pts) - PASSED
test13 (0.75 pts) - PASSED
test14 (0.75 pts) - PASSED
test15 (0.75 pts) - PASSED
test16 (0.75 pts) - PASSED
test17 (0.75 pts) - PASSED
test18 (0.75 pts) - PASSED
test19 (0.75 pts) - PASSED
test20 (0.75 pts) - PASSED
test21 (1.00 pts) - PASSED
test22 (1.00 pts) - PASSED
test23 (1.00 pts) - PASSED
test24 (1.00 pts) - PASSED
test25 (1.00 pts) - PASSED
test26 (3.00 pts) - PASSED
test27 (3.00 pts) - PASSED
test28 (3.00 pts) - PASSED
test29 (3.00 pts) - PASSED
test30 (3.00 pts) - PASSED
test31 (1.00 pts) - PASSED
test32 (1.00 pts) - PASSED
test33 (1.00 pts) - PASSED
test34 (1.00 pts) - PASSED
test35 (1.00 pts) - PASSED
test36 (1.00 pts) - PASSED
test37 (1.00 pts) - PASSED
test38 (1.00 pts) - PASSED
test39 (1.00 pts) - PASSED
test40 (1.00 pts) - PASSED
test41 (1.25 pts) - PASSED
test42 (1.25 pts) - PASSED
test43 (1.25 pts) - PASSED
test44 (1.25 pts) - PASSED
test45 (1.25 pts) - PASSED
test46 (1.25 pts) - PASSED
test47 (1.25 pts) - PASSED
test48 (1.25 pts) - PASSED
test49 (1.25 pts) - PASSED
test50 (1.25 pts) - PASSED
test51 (0.75 pts) - PASSED
test52 (0.75 pts) - PASSED
test53 (0.75 pts) - PASSED
test54 (0.75 pts) - PASSED
test55 (0.75 pts) - PASSED
test56 (0.75 pts) - PASSED
test57 (0.75 pts) - PASSED
test58 (0.75 pts) - PASSED
test59 (0.75 pts) - PASSED
test60 (0.75 pts) - PASSED
test61 (1.00 pts) - PASSED
test62 (1.00 pts) - PASSED
test63 (1.00 pts) - PASSED
test64 (1.00 pts) - PASSED
test65 (1.00 pts) - PASSED
test66 (3.00 pts) - PASSED
test67 (3.00 pts) - PASSED
test68 (3.00 pts) - PASSED
test69 (3.00 pts) - PASSED
test70 (3.00 pts) - PASSED
test71 (1.00 pts) - PASSED
test72 (1.00 pts) - PASSED
test73 (1.00 pts) - PASSED
test74 (1.00 pts) - PASSED
test75 (1.00 pts) - PASSED
test76 (1.00 pts) - PASSED
test77 (1.00 pts) - PASSED
test78 (1.00 pts) - PASSED
test79 (1.00 pts) - PASSED
test80 (1.00 pts) - PASSED
More than 10 tests passed - +10 pts (PRINT function)
Score: 120.00 / 120.00
