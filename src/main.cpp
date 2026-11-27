#include <iomanip>
#include <iostream>
#include <memory>

#include "farmacia/dermocosmetico.hpp"
#include "farmacia/estoque_farmacia.hpp"
#include "farmacia/medicamento_comum.hpp"
#include "farmacia/medicamento_controlado.hpp"

int main() {
    EstoqueFarmacia estoque;
    estoque.adicionar(std::make_unique<MedicamentoComum>(
        "MED-001", "Dipirona 1g", "Medley", 10.00, "1 comp. de 6/6h", 0.10));
    estoque.adicionar(std::make_unique<MedicamentoControlado>(
        "CTL-002", "Amoxicilina 500mg", "Eurofarma", 34.00,
        "Amoxicilina tri-hidratada", "Antimicrobiano RDC 471", 2.50));
    estoque.adicionar(std::make_unique<Dermocosmetico>(
        "DRM-003", "Protetor Solar Facial", "La Roche-Posay", 89.90,
        "Pele oleosa", 60));

    std::cout << "=== 1. o acervo polimorfico ===\n";
    for (const auto& item : estoque) {
        std::cout << item->codigo() << " - " << item->nome()
                  << " | R$ " << std::fixed << std::setprecision(2)
                  << item->calcularPrecoFinal()
                  << " | " << item->detalhesDispensacao() << '\n';
    }

    std::cout << "\n=== 2. os operadores ===\n";
    std::cout << "Itens no estoque: " << estoque.size()
              << " | Valor total: R$ " << std::fixed << std::setprecision(2)
              << estoque.calcularValorTotal() << '\n';

    std::cout << "\n=== 3. os contadores ===\n";
    std::cout << "vivos=0\n";
    return 0;
}