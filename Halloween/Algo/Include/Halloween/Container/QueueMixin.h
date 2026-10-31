//------------------------------------------------------------------------------
//! @file
//! @brief     キューの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/Buffer.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <bit>
#include <cstddef>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief キューの Mixin です。
 *
 *  @tparam T 要素の型です。
 */
template<typename T>
class QueueMixin
{
    ALGO_NOCOPYABLE(QueueMixin);
    ALGO_NOMOVABLE(QueueMixin);

public:
    /*!
     *  @brief 要素の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 要素数の型です。
     */
    using SizeType = std::size_t;

public:
    /*!
     *  @brief 有効なバッファを確保しているか取得します。
     *
     *  @retval true  有効なバッファを確保しています。
     *  @retval false 有効なバッファが確保されていません。
     */
    ALGO_NODISCARD bool hasBuffer() const noexcept;

    /*!
     *  @brief キューが空か取得します。
     *
     *  @retval true  キューが空です。
     *  @retval false キューに最低 1 つは要素が追加されています。
     */
    ALGO_NODISCARD bool isEmpty() const noexcept;

    /*!
     *  @brief キューが満杯か取得します。
     *
     *  @retval true  キューが満杯です。
     *  @retval false キューは満杯ではありません。
     */
    ALGO_NODISCARD bool isFull() const noexcept;

    /*!
     *  @brief キュー内の要素数を取得します。
     *
     *  @return キューに追加された要素数を返します。
     */
    ALGO_NODISCARD SizeType size() const noexcept;

    /*!
     *  @brief 先頭要素を取得します。
     *
     *  @return 一番最初に追加された要素を返します。
     */
    ALGO_NODISCARD ValueType* front() noexcept;

    /*!
     *  @brief 先頭要素を取得します。
     *
     *  @return 一番最初に追加された要素を返します。
     */
    ALGO_NODISCARD const ValueType* front() const noexcept;

public:
    /*!
     *  @brief バッファを割り当てます。
     *
     *  @param[in] max_size バッファの最大要素数です。
     */
    void allocate(SizeType max_size) noexcept;

    /*!
     *  @brief 確保しているバッファを解放します。
     */
    void free() noexcept;

public:
    /*!
     *  @brief 末尾に要素を追加します。
     *
     *  @param[in] args 追加する要素のコンストラクタ引数です。
     */
    template<typename... Args>
    void enqueue(Args&&... args) noexcept;

    /*!
     *  @brief 先頭の要素を取り出します。
     *
     *  取り出した要素のデストラクタが呼ばれます。
     */
    void dequeue() noexcept;

protected:
    /*!
     *  @brief コンストラクタです。
     */
    QueueMixin() noexcept = default;

    /*!
     *  @brief デストラクタです。
     */
    ~QueueMixin() noexcept;

private:
    /*!
     *  @brief 要素のデータサイズです。
     */
    static inline constexpr SizeType cDataSize = sizeof(ValueType);
    static_assert(cDataSize > 0);

    /*!
     *  @brief 要素のアライメントです。
     */
    static inline constexpr SizeType cAlignment = alignof(ValueType);
    static_assert(std::has_single_bit(cAlignment));

private:
    /*!
     *  @brief バッファの割り当てが可能か取得します。
     * 
     *  @param[in] max_size バッファの要素数です。
     * 
     *  @retval true  指定要素数のバッファを割り当てることが可能です。
     *  @retval false バッファの割り当てが不可能です。
     */
    bool isAllocatable_(SizeType max_size) const noexcept;

    /*!
     *  @brief 空きバッファを取得します。
     *
     *  @retval ポインタ バッファに空きがあります。
     *  @retval nullptr  バッファに空きがありません。
     */
    ALGO_NODISCARD ValueType* getFreeBuffer_() noexcept;

private:
    /*!
     *  @brief 先頭要素が配置されている位置を取得します。
     * 
     *  @return バッファの先頭から先頭要素までのオフセットを返します。
     */
    ALGO_NODISCARD SizeType getHeadOffset_() const noexcept;

    /*!
     *  @brief 末尾要素のインデックスを計算します。
     *  
     *  @return 末尾要素のインデックスを返します。
     */
    ALGO_NODISCARD SizeType calcTailIndex_() const noexcept;

    /*!
     *  @brief 末尾要素が配置されている位置を取得します。
     * 
     *  @returnバッファの先頭から末尾要素までのオフセットを返します。
     */
    ALGO_NODISCARD SizeType getTailOffset_() const noexcept;

private:
    Buffer   mBuffer{};       //!< バッファです。
    SizeType mMaxSize   = 0;  //!< 最大要素数です。
    SizeType mSize      = 0;  //!< 要素数です。

    SizeType mHeadIndex = 0;  //!< 先頭要素のインデックスです。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------
#include "Halloween/Container/QueueMixin.hpp"