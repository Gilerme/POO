#ifndef FARMACIA_DISPENSACAO_HPP
#define FARMACIA_DISPENSACAO_HPP

#include <string>
#include <string_view>
#include <variant>

#include "farmacia/estoque_farmacia.hpp"

enum class MotivoRecusa {
    ItemNaoEncontrado = 1,
    ReceitaObrigatoriaAusente = 2,
    ReceitaVencida = 3,
    DataEmissaoInvalida = 4
};

struct ComprovanteDispensacao {
    std::string codigoItem;
    std::string nomeItem;
    double valorCobrado;
    bool receitaRetida;
};

std::string_view descrever(MotivoRecusa motivo) noexcept;

// E4 (promessa 1): promete RESPONDER se serve
std::variant<ComprovanteDispensacao, MotivoRecusa> validarDispensacao(
    const EstoqueFarmacia& estoque,
    std::string_view codigoItem,
    bool possuiReceita,
    int diasDesdeEmissao);

// E4 (promessa 2): promete DEVOLVER um comprovante (reaproveita validarDispensacao)
ComprovanteDispensacao exigirDispensacao(
    const EstoqueFarmacia& estoque,
    std::string_view codigoItem,
    bool possuiReceita,
    int diasDesdeEmissao);

#endif