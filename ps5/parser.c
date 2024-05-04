#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include <string.h>
#include <ctype.h>


struct parser* create_parser() {
    struct parser* memory1 = calloc(1, sizeof(struct parser));
    if (memory1 == NULL) {
        return NULL;
    }

    struct command* command1 = create_command("KONIEC", "Príkaz ukončí rozohratú hru. Nastaví príslušný stav hry.", "(KONIEC|QUIT|EXIT)", 1);
    struct container* first = create_container(NULL, COMMAND, command1);
    memory1->commands = first;

    struct command* command2 = create_command("SEVER", "Presun do miestnosti nachádzajúcej sa na sever od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(SEVER|S)", 1);
    struct container* container2 = create_container(NULL, COMMAND, command2);
    first->next = container2;

    struct command* command3 = create_command("JUH", "Presun do miestnosti nachádzajúcej sa na juh od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(JUH|J)", 1);
    struct container* container3 = create_container(NULL, COMMAND, command3);
    container2->next = container3;

    struct command* command4 = create_command("VYCHOD", "Presun do miestnosti nachádzajúcej sa na východ od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(VYCHOD|V)", 1);
    struct container* container4 = create_container(NULL, COMMAND, command4);
    container3->next = container4;

    struct command* command5 = create_command("ZAPAD", "Presun do miestnosti nachádzajúcej sa na západ od aktuálnej. Zmení referenciu aktuálnej miestnosti.", "(ZAPAD|Z)", 1);
    struct container* container5 = create_container(NULL, COMMAND, command5);
    container4->next = container5;

    struct command* command6 = create_command("ROZHLIADNI SA", "Príkaz vypíše aktuálne informácie o miestnosti, v ktorej sa hráč práve nachádza.", NULL, 0);
    struct container* container6 = create_container(NULL, COMMAND, command6);
    container5->next = container6;

    struct command* command7 = create_command("PRIKAZY", "Príkaz vypíše na obrazovku zoznam všetkých príkazov, ktoré hra poskytuje.", NULL, 0);
    struct container* container7 = create_container(NULL, COMMAND, command7);
    container6->next = container7;

    struct command* command8 = create_command("VERZIA", "Príkaz zobrazí číslo verzie hry, ľubovoľný sprievodný text a meno a priezvisko autora s kontaktom (e-mailová adresa, webová stránka).", NULL, 0);
    struct container* container8 = create_container(NULL, COMMAND, command8);
    container7->next = container8;

    struct command* command9 = create_command("RESTART", "Znovu spustí hru od začiatku. Zmení stav hry na požadovaný.", NULL, 0);
    struct container* container9 = create_container(NULL, COMMAND, command9);
    container8->next = container9;

    struct command* command10 = create_command("O HRE", "Príkaz zobrazí krátky text, ktorý poslúži ako úvod do príbehu. Ako dobrý začiatok sa javí známy text: Kde bolo tam bolo, …", NULL, 0);
    struct container* container10 = create_container(NULL, COMMAND, command10);
    container9->next = container10;

    struct command* command11 = create_command("VEZMI", "Vloží predmet z miestnosti do batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš vziať.).", NULL, 0);
    struct container* container11 = create_container(NULL, COMMAND, command11);
    container10->next = container11;

    struct command* command12 = create_command("POLOZ", "Položí predmet z batohu do miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš položiť.).", NULL, 0);
    struct container* container12 = create_container(NULL, COMMAND, command12);
    container11->next = container12;

    struct command* command13 = create_command("INVENTAR", "Zobrazí obsah hráčovho batohu.", NULL, 0);
    struct container* container13 = create_container(NULL, COMMAND, command13);
    container12->next = container13;


    struct command* command14 = create_command("POUZI", "Použije predmet z batohu alebo miestnosti. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš použiť.).", NULL, 0);
    struct container* container14 = create_container(NULL, COMMAND, command14);
    container13->next = container14;

    struct command* command15 = create_command("PRESKUMAJ", "Vypíše opis predmetu, ktorý sa musí nachádzať v miestnosti alebo batohu. Príkaz má jeden povinný parameter, ktorým je názov predmetu. Ak predmet nebude zadaný alebo sa nenájde v batohu alebo v miestnosti, program vypíše na obrazovku vhodnú hlášku (napr. Neviem, čo chceš preskúmať.).", NULL, 0);
    struct container* container15 = create_container(NULL, COMMAND, command15);
    container14->next = container15;

    struct command* command16 = create_command("NAHRAJ", "Príkaz zabezpečí nahratie uloženej pozície hry z disku. Voliteľným parametrom je cesta k súboru.", "(NAHRAJ|LOAD)", 1);
    struct container* container16 = create_container(NULL, COMMAND, command16);
    container15->next = container16;

    struct command* command17 = create_command("ULOZ", "Príkaz uloží stav rozohratej hry na disk. Voliteľným parametrom je cesta k súboru.", "(ULOZ|SAVE)", 1);
    struct container* container17 = create_container(NULL, COMMAND, command17);
    container16->next = container17;

    memory1->history = NULL;

    return memory1;
}


struct parser* destroy_parser(struct parser* parser) {
    if (parser == NULL) {
        return NULL;
    }
    
    if (parser->history != NULL) {
        destroy_containers(parser->history);
    }
    
    if (parser->commands != NULL) {
        destroy_containers(parser->commands);
    }

    free(parser);

    return NULL;
}


struct command* parse_input(struct parser* parser, char* input) {
    if (input == NULL || parser == NULL) {
        return NULL;
    }

    char* cutting_input = calloc(strlen(input) + 1, sizeof(char));
    if (cutting_input == NULL) {
        return NULL;
    }
    
    int i = 0, j = 0;
    while (input[i]) {
        if (!isspace((unsigned char)input[i])) {
            cutting_input[j++] = input[i];
        }
        else if (j > 0 && !isspace((unsigned char)cutting_input[j - 1])) {
            cutting_input[j++] = ' ';
        }
        i++;
    }
    if(!isalpha(cutting_input[j - 1])){
         cutting_input[j - 1] = '\0';
    }
    else{
        cutting_input[j] = '\0';
    }
    for (int v = 0; cutting_input[v]; v++) {
        cutting_input[v] = (char)toupper((unsigned char)cutting_input[v]);
    }
    struct command* cmd = (struct command*) get_from_container_by_name(parser->commands, cutting_input);

    free(cutting_input);

    return cmd;

}


