#include "farmacia/medicamento_controlado.hpp"

#include <sstream>
#include <utility>

int MedicamentoControlado::vivos_ = 0;
int MedicamentoControlado::criados_ = 0;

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
      taxaEscrituracao_(taxaEscrituracao) {
    ++vivos_;
    ++criados_;
}

MedicamentoControlado::~MedicamentoControlado() {
    --vivos_;
}

int MedicamentoControlado::vivos() noexcept {
    return vivos_;
}

int MedicamentoControlado::criados() noexcept {
    return criados_;
}

const std::string& MedicamentoControlado::principioAtivo() const noexcept {
    return principioAtivo_;
}

const std::string& MedicamentoControlado::listaAnvisa() const noexcept {
    return listaAnvisa_;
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