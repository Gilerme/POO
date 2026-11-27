#ifndef FARMACIA_MEDICAMENTO_CONTROLADO_HPP
#define FARMACIA_MEDICAMENTO_CONTROLADO_HPP

#include "farmacia/controlado_anvisa.hpp"
#include "farmacia/item_farmacia.hpp"

class MedicamentoControlado final : public ItemFarmacia, public ControladoAnvisa {
private:
    std::string principioAtivo_;
    std::string listaAnvisa_;
    double taxaEscrituracao_;

    static int vivos_;
    static int criados_;

public:
    MedicamentoControlado(std::string codigo,
                          std::string nome,
                          std::string fabricante,
                          double precoBase,
                          std::string principioAtivo,
                          std::string listaAnvisa,
                          double taxaEscrituracao);

    ~MedicamentoControlado() override;

    static int vivos() noexcept;
    static int criados() noexcept;

    const std::string& principioAtivo() const noexcept;
    const std::string& listaAnvisa() const noexcept;

    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;

    bool exigeRetencaoReceita() const override;
    std::string tipoReceituario() const override;
};

#endif