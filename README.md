
## raspored

- [cpp98](cpp98) sadrzi osnovne traitove rekurzivne izracune makroe i liste tipova
- [cpp11](cpp11) sadrzi pakete tipova detekciju izraza konstantne funkcije i prosljedjivanje
- [cpp14](cpp14) sadrzi prosirene konstantne funkcije lambde i sekvence indeksa
- [cpp17](cpp17) sadrzi konstantno grananje fold izraze standardne pozive i dedukciju tipova klase
- [cpp20](cpp20) sadrzi koncepte konstantno izracunavanje i klasne vrijednosne template argumente

## kompiliranje i pokretanje

iz korijena projekta kompiliraj jednu datoteku pomocu `g++`, pa pokreni nastali program. na primjer:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic cpp17/c17_2.cpp -o /tmp/c17_2
/tmp/c17_2
```

opcija `-std=c++17` odgovara mapi `cpp17`; za datoteke iz drugih mapa promijeni broj standarda i putanju do datoteke. program se u ovom primjeru sprema u `/tmp/c17_2`.
