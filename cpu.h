#ifndef CPU_H_
#define CPU_H_

/*
 *
 *  Wykonać projekt mikroprocesora oraz układów towarzyszących zgodnie z przedstawionymi we wstępie do instrukcji specyfikacją i ograniczeniami. Ponadto mikroprocesor musi:

    mieć możliwość zaadresowania 4096 słów pamięci operacyjnej,
    wspierać adresowania: domyślne, natychmiastowe, bezpośrednie,
    wspierać segmentację pamięci z podziałem na segment kodu programu i segment danych,
    posiadać odpowiednią liczbę rejestrów segmentowych,
    posiadać rejestr licznika rozkazów (tylko do odczytu),
    posiadać 4 rejestry uniwersalne,
    obsługiwać stos,
    wykonywać rozkazy:
        przesyłanie danych rej-nat, rej-rej, rej-pam,
        dodawanie/odejmowanie rej-nat, rej-rej, rej-pam,
        porównywanie rej-rej, rej-nat, rej-pam,
        wywołanie podprogramu z adresem okrełonym jako rej lub liczba, z automatyczną obsługą zmiennych lokalnych,
        wykonywanie skoku bezwarunkowego,
        wykonywanie skoków warunkowych gdy większe, mniejsze, równe,
        wyliczanie wartości funkcji logicznych dla rej-rej.
Podstawową długością słowa mikroprocesora jest 8 bitów. Rejestr znaczników musi być aktualizowany po wykonaniu odpowiednik rozkazów. Słowo rozkazu mikroprocesora MUSI posiadać zmienną długość. Długość słowa na magistrali danych mikroprocesora ma wynosić 8 bitów. W pamięci należy przygotować program, który będzie demonstrował możliwości mikroprocesora (treść pseudokodu wraz z treścią assemblera należy zamieścić w sprawozdaniu).

 */

typedef word_t char;



#endif // CPU_H_
