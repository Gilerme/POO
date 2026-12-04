#ifndef FARMACIA_ACERVO_FARMACIA_HPP
#define FARMACIA_ACERVO_FARMACIA_HPP

#include <iomanip>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "farmacia/controlado_anvisa.hpp"
#include "farmacia/item_farmacia.hpp"

template <typename T>
class AcervoFarmacia : private std::vector<std::unique_ptr<T>> {
    // T2: restricoes na definicao do template com razao no dominio
    static_assert(!std::is_pointer_v<T> && !std::is_reference_v<T>,
                  "AcervoFarmacia<T> exige um tipo de entidade puro (nao ponteiro ou referencia), "
                  "pois gerencia posse exclusiva via std::unique_ptr");

    static_assert(std::has_virtual_destructor_v<T>,
                  "AcervoFarmacia<T> exige destrutor virtual em T para destruir "
                  "itens polimorficos da farmacia com seguranca");

private:
    using Base = std::vector<std::unique_ptr<T>>;

public:
    AcervoFarmacia() = default;

    using Base::begin;
    using Base::cbegin;
    using Base::cend;
    using Base::empty;
    using Base::end;
    using Base::size;

    AcervoFarmacia& operator+=(std::unique_ptr<T> item) {
        if (item != nullptr) {
            Base::push_back(std::move(item));
        }
        return *this;
    }

    void adicionar(std::unique_ptr<T> item) {
        *this += std::move(item);
    }

    // E2: ausencia e resposta normal na consulta de preco por codigo
    std::optional<double> consultarPrecoPorCodigo(std::string_view codigoBusca) const noexcept {
        if constexpr (std::is_base_of_v<ItemFarmacia, T>) {
            for (const auto& item : *this) {
                if (item->codigo() == codigoBusca) {
                    return item->calcularPrecoFinal();
                }
            }
        } else {
            static_cast<void>(codigoBusca);
        }
        return std::nullopt;
    }

    // T3: decisao em tempo de compilacao com if constexpr (cada ramo usa interface exclusiva de T)
    std::string gerarResumoSetor() const {
        std::ostringstream oss;
        if constexpr (std::is_base_of_v<ItemFarmacia, T>) {
            double total = 0.0;
            for (const auto& item : *this) {
                total += item->calcularPrecoFinal();
            }
            oss << "Balcao comercial: " << this->size()
                << " itens | Valor total: R$ " << std::fixed << std::setprecision(2) << total;
        } else if constexpr (std::is_base_of_v<ControladoAnvisa, T>) {
            int retidos = 0;
            for (const auto& item : *this) {
                if (item->exigeRetencaoReceita()) {
                    ++retidos;
                }
            }
            oss << "Escrituracao SNGPC: " << this->size()
                << " registros | Receitas retidas: " << retidos;
        }
        return oss.str();
    }

    double calcularValorTotal() const {
        double total = 0.0;
        if constexpr (std::is_base_of_v<ItemFarmacia, T>) {
            for (const auto& item : *this) {
                total += item->calcularPrecoFinal();
            }
        }
        return total;
    }
};

#endif