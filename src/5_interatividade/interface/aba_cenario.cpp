// Aba Cenário - Objetos e materiais (requisito 1.3)
#include "5_interatividade/interface/interface.h"

namespace cg {

void Interface::abaCenario() {
    ui.titulo("Objetos (selecione aqui ou na imagem)");
    std::string itens;
    for (auto& o : cena.objetos) {
        if (!itens.empty()) itens += "\n";
        itens += o->nome + ":  " + o->resumoPartes();
    }
    int escolhido = selecionado;
    if (ui.lista(itens, (int)cena.objetos.size(), escolhido)) selecionar(escolhido);

    if (selecionado < 0) return;
    Objeto& o = *cena.objetos[selecionado];
    ui.titulo("Material: " + o.nome);
    std::string nomes;
    int atual = 0;
    for (int i = 0; i < (int)cena.materiais.size(); i++) {
        if (i > 0) nomes += i % 4 == 0 ? "\n" : ";";
        nomes += cena.materiais[i]->nome;
        if (cena.materiais[i].get() == o.material) atual = i;
    }
    if (ui.opcoes(nomes, 4, 2, atual)) {
        o.material = cena.materiais[atual].get();
        ui.alterou = true;
    }
}

} // namespace cg
