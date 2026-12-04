#ifndef FARMACIA_MEDICAMENTO_COMUM_HPP
#define FARMACIA_MEDICAMENTO_COMUM_HPP

#include "farmacia/contador_instancias.hpp"
#include "farmacia/item_farmacia.hpp"

class MedicamentoComum final : public ItemFarmacia,
                               public ContadorInstancias<MedicamentoComum> {
private:
    std::string posologia_;
    double descontoConvenio_;

public:
    MedicamentoComum(std::string codigo,
                     std::string nome,
                     std::string fabricante,
                     double precoBase,
                     std::string posologia,
                     double descontoConvenio);

    ~MedicamentoComum() override = default;

    const std::string& posologia() const noexcept;
    double descontoConvenio() const noexcept;

    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;
};

#endif