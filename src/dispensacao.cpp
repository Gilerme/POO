#include "farmacia/dispensacao.hpp"

#include "farmacia/erros_farmacia.hpp"

std::string_view descrever(MotivoRecusa motivo) noexcept {
    switch (motivo) {
        case MotivoRecusa::ItemNaoEncontrado:
            return "Item nao encontrado no estoque da farmacia";
        case MotivoRecusa::ReceitaObrigatoriaAusente:
            return "Medicamento controlado exige retencao de receita Anvisa";
        case MotivoRecusa::ReceitaVencida:
            return "Receita vencida (prazo sanitario de 10 dias excedido)";
        case MotivoRecusa::DataEmissaoInvalida:
            return "Data de emissao da receita invalida (dias negativos)";
    }
    return "Motivo de recusa desconhecido";
}

std::variant<ComprovanteDispensacao, MotivoRecusa> validarDispensacao(
    const EstoqueFarmacia& estoque,
    std::string_view codigoItem,
    bool possuiReceita,
    int diasDesdeEmissao) {
    if (diasDesdeEmissao < 0) {
        return MotivoRecusa::DataEmissaoInvalida;
    }

    const ItemFarmacia* encontrado = nullptr;
    for (const auto& item : estoque) {
        if (item->codigo() == codigoItem) {
            encontrado = item.get();
            break;
        }
    }

    if (encontrado == nullptr) {
        return MotivoRecusa::ItemNaoEncontrado;
    }

    if (encontrado->requerReceitaControlada()) {
        if (!possuiReceita) {
            return MotivoRecusa::ReceitaObrigatoriaAusente;
        }
        if (diasDesdeEmissao > 10) {
            return MotivoRecusa::ReceitaVencida;
        }
    }

    return ComprovanteDispensacao{
        encontrado->codigo(),
        encontrado->nome(),
        encontrado->calcularPrecoFinal(),
        encontrado->requerReceitaControlada()
    };
}

ComprovanteDispensacao exigirDispensacao(
    const EstoqueFarmacia& estoque,
    std::string_view codigoItem,
    bool possuiReceita,
    int diasDesdeEmissao) {
    auto resultado = validarDispensacao(
        estoque, codigoItem, possuiReceita, diasDesdeEmissao);

    if (std::holds_alternative<ComprovanteDispensacao>(resultado)) {
        return std::get<ComprovanteDispensacao>(std::move(resultado));
    }

    const MotivoRecusa motivo = std::get<MotivoRecusa>(resultado);
    const std::string detalhe(descrever(motivo));

    if (motivo == MotivoRecusa::ItemNaoEncontrado) {
        throw ErroItemIndisponivel(detalhe, 404);
    }
    throw ErroPrescricaoInvalida(detalhe, static_cast<int>(motivo));
}