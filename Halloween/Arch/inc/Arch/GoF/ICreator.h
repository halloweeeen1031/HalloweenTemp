//------------------------------------------------------------------------------
/*! @file
 *  @brief      プロダクトを生成するインターフェース - Factory Method パターン
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <memory>
#include <type_traits>
//------------------------------------------------------------------------------
namespace halloween::creational {
//------------------------------------------------------------------------------
/*!
 *  @brief  抽象クラスを要求します。
 *  @tparam T 抽象クラス
 */
template<class T>
concept Abstract = std::is_abstract_v<T>;
//------------------------------------------------------------------------------
/*!
 *  @brief  プロダクトを生成するためのインターフェースです。
 *  @tparam ProductID 生成するプロダクトの ID
 *  @tparam Product   生成するプロダクト
 */
template<typename ProductID, Abstract IProduct>
class ICreator
{
public:
    /*!
     *  @brief 生成するプロダクトです。
     */
    using Product = std::unique_ptr<IProduct>;

public:
    /*!
     *  @brief デストラクタです。
     */
    virtual ~ICreator() noexcept = default;

public:
    /*!
     *  @brief     プロダクトを生成します。
     *  @param[in] 生成するプロダクトの ID
     */
    virtual Product create(const ProductID id) const = 0;
};
//------------------------------------------------------------------------------
}  //  namespace halloween::creational
//------------------------------------------------------------------------------