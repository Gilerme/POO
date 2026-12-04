#include "farmacia/medicamento_controlado.hpp"

#include <sstream>
#include <utility>

MedicamentoControlado::MedicamentoControlado(std::string codigo,
                                             std::string nome,
                                             std::string fabricante,
                                             double precoBase,
                                             std::string principioAtivo,
                                             std::string listaAnvisa,
                                             double taxaEscrituracao)
    : ItemFarmacia(std::move(codigo),
                   std::move(nome),
                   std::move(fabricante),
                   precoBase),
      principioAtivo_(std::move(principioAtivo)),
      listaAnvisa_(std::move(listaAnvisa)),
      taxaEscrituracao_(taxaEscrituracao) {}

const std::string& MedicamentoControlado::principioAtivo() const noexcept {
    return principioAtivo_;
}

const std::string& MedicamentoControlado::listaAnvisa() const noexcept {
    return listaAnvisa_;
}

bool MedicamentoControlado::requerReceitaControlada() const noexcept {
    return exigeRetencaoReceita();
}

double MedicamentoControlado::calcularPrecoFinal() const {
    return precoBase() + taxaEscrituracao_;
}

std::string MedicamentoControlado::detalhesDispensacao() const {
    std::ostringstream oss;
    oss << tipoReceituario() << " | Principio ativo: " << principioAtivo_
        << " | Taxa SNGPC: " << formatarMoeda(taxaEscrituracao_);
    return oss.str();
}

bool MedicamentoControlado::exigeRetencaoReceita() const {
    return true;
}

std::string MedicamentoControlado::tipoReceituario() const {
    return "Retencao de receita Anvisa (" + listaAnvisa_ + ")";
}