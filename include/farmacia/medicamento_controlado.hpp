#ifndef FARMACIA_MEDICAMENTO_CONTROLADO_HPP
#define FARMACIA_MEDICAMENTO_CONTROLADO_HPP

#include "farmacia/contador_instancias.hpp"
#include "farmacia/controlado_anvisa.hpp"
#include "farmacia/item_farmacia.hpp"

class MedicamentoControlado final : public ItemFarmacia,
                                    public ControladoAnvisa,
                                    public ContadorInstancias<MedicamentoControlado> {
private:
    std::string principioAtivo_;
    std::string listaAnvisa_;
    double taxaEscrituracao_;

public:
    MedicamentoControlado(std::string codigo,
                          std::string nome,
                          std::string fabricante,
                          double precoBase,
                          std::string principioAtivo,
                          std::string listaAnvisa,
                          double taxaEscrituracao);

    ~MedicamentoControlado() override = default;

    const std::string& principioAtivo() const noexcept;
    const std::string& listaAnvisa() const noexcept;

    bool requerReceitaControlada() const noexcept override;
    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;

    bool exigeRetencaoReceita() const override;
    std::string tipoReceituario() const override;
};

#endif