#include <iomanip>
#include <iostream>
#include <memory>

#include "farmacia/contrato.hpp"
#include "farmacia/dermocosmetico.hpp"
#include "farmacia/dispensacao.hpp"
#include "farmacia/erros_farmacia.hpp"
#include "farmacia/estoque_farmacia.hpp"
#include "farmacia/medicamento_comum.hpp"
#include "farmacia/medicamento_controlado.hpp"

namespace {

int totalVivos() noexcept {
    return MedicamentoComum::vivos
         + MedicamentoControlado::vivos
         + Dermocosmetico::vivos;
}

int totalCriados() noexcept {
    return MedicamentoComum::criados
         + MedicamentoControlado::criados
         + Dermocosmetico::criados;
}

void imprimirTentativaDispensacao(const EstoqueFarmacia& estoque,
                                  std::string_view codigo,
                                  bool possuiReceita,
                                  int diasEmissao) {
    const auto res = validarDispensacao(estoque, codigo, possuiReceita, diasEmissao);
    std::cout << "  [" << codigo << "] ";
    if (const auto* comp = std::get_if<ComprovanteDispensacao>(&res)) {
        std::cout << "APROVADO -> " << comp->nomeItem
                  << " | R$ " << std::fixed << std::setprecision(2)
                  << comp->valorCobrado << '\n';
    } else {
        const auto motivo = std::get<MotivoRecusa>(res);
        std::cout << "RECUSADO -> " << descrever(motivo) << '\n';
    }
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

        std::cout << "\n=== 4. os templates ===\n";
        LivroControlados livroSngpc;
        livroSngpc += std::make_unique<MedicamentoControlado>(
            "CTL-005", "Azitromicina 500mg", "Medley", 42.00,
            "Azitromicina di-hidratada", "Antimicrobiano RDC 471", 2.50);

        std::cout << "Instancia 1 (EstoqueFarmacia): "
                  << estoque.gerarResumoSetor() << '\n';
        std::cout << "Instancia 2 (LivroControlados): "
                  << livroSngpc.gerarResumoSetor() << '\n';
        std::cout << "Contadores CRTP separados -> "
                  << "MedicamentoComum(vivos=" << MedicamentoComum::vivos
                  << ", criados=" << MedicamentoComum::criados << ") | "
                  << "MedicamentoControlado(vivos=" << MedicamentoControlado::vivos
                  << ", criados=" << MedicamentoControlado::criados << ") | "
                  << "Dermocosmetico(vivos=" << Dermocosmetico::vivos
                  << ", criados=" << Dermocosmetico::criados << ")\n";

        std::cout << "\n=== 5. os erros ===\n";
        std::cout << "E3 (validarDispensacao - 1 aprovada e 4 recusadas):\n";
        imprimirTentativaDispensacao(estoque, "MED-001", false, 0);
        imprimirTentativaDispensacao(estoque, "MED-999", false, 0);
        imprimirTentativaDispensacao(estoque, "CTL-002", false, 2);
        imprimirTentativaDispensacao(estoque, "CTL-002", true, 15);
        imprimirTentativaDispensacao(estoque, "CTL-002", true, -1);

        const auto precoAusente = estoque.consultarPrecoPorCodigo("MED-999");
        std::cout << "E2 (optional consulta MED-999): "
                  << (precoAusente.has_value() ? "encontrado" : "nullopt (ausencia normal)")
                  << '\n';

        std::cout << "E4 (par de promessas com mesma entrada 'CTL-002' sem receita):\n";
        const auto promessa1 = validarDispensacao(estoque, "CTL-002", false, 2);
        std::cout << "  validarDispensacao -> devolveu motivo: "
                  << descrever(std::get<MotivoRecusa>(promessa1)) << '\n';
        try {
            const auto comprovante = exigirDispensacao(estoque, "CTL-002", false, 2);
            static_cast<void>(comprovante);
        } catch (const ErroPrescricaoInvalida& e) {
            std::cout << "  exigirDispensacao  -> lancou ErroPrescricaoInvalida (codigo="
                      << e.codigoMotivo() << "): " << e.what() << '\n';
        }
    }

    std::cout << "depois do escopo: vivos=" << totalVivos()
              << " criados=" << totalCriados() << '\n';
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}