//------------------------------------------------------------------------------
//! @file
//! @brief     コンテナ共通で使用するバッファです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/MacroDefine.h"

// std
#include <bit>
#include <cstddef>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief コンテナ共通で使用するバッファです。
 */
class Buffer final
{
    ALGO_NOCOPYABLE(Buffer);
    ALGO_NOMOVABLE(Buffer);

public:
    /*!
     *  @brief バッファのサイズ型です。
     */
    using SizeType = std::size_t;

public:
    /*!
     *  @brief コンストラクタです。
     * 
     *  @details バッファが空の状態で初期化されます。
     */
    ALGO_NODISCARD explicit Buffer() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] buffer_size バッファサイズです。
     * 
     *  @details アライメントはデフォルト値で初期化されます。
     * 
     *  @see allocate
     */
    ALGO_NODISCARD explicit Buffer(SizeType buffer_size) noexcept;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] buffer_size バッファサイズです。
     *  @param[in] alignment   アライメントです。
     * 
     *  @see allocate
     */
    ALGO_NODISCARD explicit Buffer(SizeType buffer_size, SizeType alignment) noexcept;

    /*!
     *  @brief デストラクタです。
     * 
     *  @see free
     */
    ~Buffer() noexcept;

public:
    /*!
     *  @brief バッファが確保されているかを取得します。
     *
     *  @retval true  バッファが確保されています。
     *  @retval false バッファが確保されていません。
     */
    ALGO_NODISCARD bool isAllocated() const noexcept
    {
        return (mBuffer != nullptr);
    }

    /*!
     *  @brief バッファを取得します。
     * 
     *  @return 確保したバッファを返します。
     */
    ALGO_NODISCARD std::byte* data() noexcept
    {
        return mBuffer;
    }

    /*!
     *  @brief バッファを取得します。
     * 
     *  const 版です。
     *
     *  @return 確保したバッファを返します。
     */
    ALGO_NODISCARD const std::byte* data() const noexcept
    {
        return mBuffer;
    }

public:
    /*!
     *  @brief 確保しているバッファの指定位置のデータを取得します。
     *
     *  @param[in] index 参照するインデックスです。
     *
     *  @retval ポインタ 確保しているバッファから指定位置のデータを取得できました。
     *  @retval nullptr  指定位置にデータがありません。
     */
    ALGO_NODISCARD std::byte* get(SizeType index) noexcept;

    /*!
     *  @brief 確保しているバッファの指定位置のデータを取得します。
     *
     *  const 版です。
     *
     *  @param[in] index 参照するインデックスです。
     *
     *  @retval ポインタ 確保しているバッファから指定位置のデータを取得できました。
     *  @retval nullptr  指定位置にデータがありません。
     */
    ALGO_NODISCARD const std::byte* get(SizeType index) const noexcept;

public:
    /*!
     *  @brief バッファを確保します。
     * 
     *  @param[in] buffer_size 確保するバッファサイズです。
     *  @param[in] alignment   確保するバッファのアライメントです。
     * 
     *  @pre 確保しているバッファがないことが前提です。
     *  @pre バッファサイズは 0 より大きい値である必要があります。
     *  @pre アライメントは 2 のべき乗である必要があります。
     * 
     *  [::operator new[] - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/new/op_new[].html)
     */
    void allocate(SizeType buffer_size, SizeType alignment) noexcept;

    /*!
     *  @brief バッファを解放します。
     * 
     *  @details 確保しているバッファがない場合は何も行いません。
     * 
     *  [::operator delete[] - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/new/op_delete[].html)
     */
    void free() noexcept;

private:
    /*!
     *  @brief バッファサイズが有効かを取得します。
     *
     *  @param[in] size バッファサイズです。
     *
     *  @retval true  バッファサイズが有効な値です。
     *  @retval false バッファサイズが無効な値です。
     */
    ALGO_NODISCARD bool isSizeValid_(SizeType size) const noexcept;

    /*!
     *  @brief アライメントが有効かを取得します。
     *
     *  @param[in] alignment アライメントです。
     *
     *  @retval true  アライメントが有効な値です。
     *  @retval false アライメントが無効な値です。
     */
    ALGO_NODISCARD bool isAlignmentValid_(SizeType alignment) const noexcept;

    /*!
     *  @brief バッファを確保することが可能かを取得します。
     *
     *  @param[in] buffer_size バッファサイズです。
     *  @param[in] alignment   アライメントです。
     *
     *  @retval true  引数で指定したバッファは確保できます。
     *  @retval false 引数で指定したバッファは確保できません。
     */
    ALGO_NODISCARD bool isAllocatable_(SizeType buffer_size, SizeType alignment) const noexcept;

private:
    std::byte* mBuffer = nullptr; //!< バッファです。

    SizeType mSize      = 0;  //!< バッファサイズです。
    SizeType mAlignment = 0;  //!< バッファのアライメントです。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------