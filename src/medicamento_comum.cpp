#include "farmacia/medicamento_comum.hpp"

#include <sstream>
#include <utility>

int MedicamentoComum::vivos_ = 0;
int MedicamentoComum::criados_ = 0;

MedicamentoComum::MedicamentoComum(std::string codigo,
                                   std::string nome,
                                   std::string fabricante,
                                   double precoBase,
                                   std::string posologia,
                                   double descontoConvenio)
    : ItemFarmacia(std::move(codigo),
                   std::move(nome),
                   std::move(fabricante),
                   precoBase),
      posologia_(std::move(posologia)),
      descontoConvenio_(descontoConvenio) {
    ++vivos_;
    ++criados_;
}

MedicamentoComum::~MedicamentoComum() {
    --vivos_;
}

int MedicamentoComum::vivos() noexcept {
    return vivos_;
}

int MedicamentoComum::criados() noexcept {
    return criados_;
}

const std::string& MedicamentoComum::posologia() const noexcept {
    return posologia_;
}

double MedicamentoComum::descontoConvenio() const noexcept {
    return descontoConvenio_;
}

double MedicamentoComum::calcularPrecoFinal() const {
    return precoBase() * (1.0 - descontoConvenio_);
}

std::string MedicamentoComum::detalhesDispensacao() const {
    std::ostringstream oss;
    oss << "Venda livre/tarja vermelha | Posologia: " << posologia_
        << " | Desconto convenio: "
        << static_cast<int>(descontoConvenio_ * 100.0) << "%";
    return oss.str();
}