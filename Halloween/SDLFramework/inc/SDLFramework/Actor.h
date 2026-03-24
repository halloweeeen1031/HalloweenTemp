//------------------------------------------------------------------------------
/*! @file
 *  @brief      アクター
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"

// std
#include <memory>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class IComponent;
//------------------------------------------------------------------------------
/*!
 *  @brief コンポーネント ID
 */
using ComponentID = u64;
//------------------------------------------------------------------------------
class Actor
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    Actor();

    /*!
     *  @brief デストラクタです。
     */
    virtual ~Actor() noexcept;

public:
    /*!
     *  @brief     コンポーネントを取得します。
     *  @param[in] 取得するコンポーネントの ID
     *  @return    コンポーネントが追加されていた場合は 有効なポインタを返します。
     */
    IComponent* getComponent(ComponentID comp_id) const noexcept;

    /*!
     *  @brief            コンポーネントを取得します。
     *  @tparam Component 取得するコンポーネント
     *  @param[in]        取得するコンポーネントの ID
     *  @return           コンポーネントが追加されていた場合は 有効なポインタを返します。
     */
    template<class Component>
        requires std::is_base_of_v<IComponent, Component>
    Component* getComponent(ComponentID comp_id) const noexcept;

public:
    /*!
     *  @brief             コンポーネントを追加します。
     *  @tparam  Component 追加するコンポーネント
     *  @tparam  Args      追加するコンポーネントのコンストラクタの引数
     *  @param[in] comp_id コンポーネントに割り当てる ID
     *  @param[in] args    コンポーネントのコンストラクタに渡す引数
     *  @return            コンポーネントを新規追加した場合は true を返します。
     */
    template<class Component, typename... Args>
        requires std::is_base_of_v<IComponent, Component>
    bool addComponent(ComponentID comp_id, Args&&... args) noexcept;

    /*!
     *  @brief             コンポーネントを削除します。
     *  @tparam  ID        削除するコンポーネントの ID
     *  @param[in] comp_id コンポーネントに割り当てる ID
     *  @return            コンポーネントを削除した場合は true を返します。
     */
    bool removeComponent(ComponentID comp_id) noexcept;

private:
    /*!
     *  @brief コンポーネントのポインタ
     */
    using ComponentPtr = std::unique_ptr<IComponent>;

    /*!
     *  @brief コンポーネントテーブルです。
     */
    using ComponentTable = std::unordered_map<ComponentID, ComponentPtr>;

private:
    ComponentTable mCompTable; //! コンポーネントテーブル
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#include "SDLFramework/Actor.hpp"
//------------------------------------------------------------------------------