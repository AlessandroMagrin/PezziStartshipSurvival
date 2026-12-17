#include "GameFactory.h"

using namespace std;

Item* GameFactory::creaItem(const RawItemData& dati) {
    if (dati.tipo == "KIT_RIPARAZIONE") {
        return new KitRiparazione(dati);
    }
    if (dati.tipo == "CELLA_CARBURANTE") {
        return new CellaCarburante(dati);
    }
    if (dati.tipo == "RAZIONE") {
        return new Razione(dati);
    }
    if (dati.tipo == "SCUDO") {
        return new ScudoDeflettore(dati);
    }
    if (dati.tipo == "ESTRATTORE") {
        return new EstrattoreMinerario(dati);
    }
    if (dati.tipo == "MERCE") {
        if (dati.illegalita > 0) {
            return new MerceContrabbando(dati);
        }
        return new Merce(dati);
    }
    return nullptr;
}

Evento* GameFactory::creaEvento(const RawEventoData& dati) {
    if (dati.tipo == "AMBIENTALE") {
        return new EventoAmbientale(dati);
    }
    if (dati.tipo == "INCONTRO") {
        return new EventoIncontro(dati);
    }
    if (dati.tipo == "EQUIPAGGIO") {
        return new EventoEquipaggio(dati);
    }
    return nullptr;
}
