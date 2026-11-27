#include <iomanip>
#include <iostream>
#include <memory>

#include "farmacia/contrato.hpp"
#include "farmacia/dermocosmetico.hpp"
#include "farmacia/estoque_farmacia.hpp"
#include "farmacia/medicamento_comum.hpp"
#include "farmacia/medicamento_controlado.hpp"

namespace {

int totalVivos() noexcept {
    return MedicamentoComum::vivos()
         + MedicamentoControlado::vivos()
         + Dermocosmetico::vivos();
}

int totalCriados() noexcept {
    return MedicamentoComum::criados()
         + MedicamentoControlado::criados()
         + Dermocosmetico::criados();
}

}  // namespace

int main() {
    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        EstoqueFarmacia estoque;
        estoque.adicionar(std::make_unique<MedicamentoComum>(
            "MED-001", "Dipirona 1g", "Medley", 10.00, "1 comp. de 6/6h", 0.10));
        estoque.adicionar(std::make_unique<MedicamentoControlado>(
            "CTL-002", "Amoxicilina 500mg", "Eurofarma", 34.00,
            "Amoxicilina tri-hidratada", "Antimicrobiano RDC 471", 2.50));
        estoque.adicionar(std::make_unique<Dermocosmetico>(
            "DRM-003", "Protetor Solar Facial", "La Roche-Posay", 89.90,
            "Pele oleosa", 60));

        for (const auto& item : estoque) {
            std::cout << *item << '\n';
        }

        std::cout << "=== 2. os operadores ===\n";
        estoque += std::make_unique<MedicamentoComum>(
            "MED-004", "Paracetamol 750mg", "Eurofarma", 12.50,
            "1 comp. de 8/8h", 0.20);

        std::cout << "Item adicionado via operator+=:\n"
                  << *(*std::prev(estoque.end())) << '\n';
        std::cout << "Total no estoque: " << estoque.size()
                  << " itens | Valor total: R$ "
                  << std::fixed << std::setprecision(2)
                  << estoque.calcularValorTotal() << '\n';

        std::cout << "\n=== 3. os contadores ===\n";
        std::cout << "dentro do escopo: vivos=" << totalVivos()
                  << " criados=" << totalCriados() << '\n';
    }

    std::cout << "depois do escopo: vivos=" << totalVivos()
              << " criados=" << totalCriados() << '\n';
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}