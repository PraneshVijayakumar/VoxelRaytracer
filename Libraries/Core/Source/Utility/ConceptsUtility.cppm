export module Core.Utility.ConceptsUtility;

import std;

export namespace forge
{
    template <typename Type>
    concept boolIntegral = std::same_as<std::remove_cvref_t<Type>, bool>;

    template <typename Type>
    concept nonBoolIntegral = std::integral<std::remove_cvref_t<Type>> &&
                              !std::same_as<std::remove_cvref_t<Type>, bool>;

    template <typename Type>
    concept nonBoolSignedIntegral = std::signed_integral<std::remove_cvref_t<Type>> &&
                                    !std::same_as<std::remove_cvref_t<Type>, bool>;

    template <typename Type>
    concept nonBoolUnsignedIntegral = std::unsigned_integral<std::remove_cvref_t<Type>> &&
                                      !std::same_as<std::remove_cvref_t<Type>, bool>;

    template <typename Type>
    concept floatingPoint = std::same_as<std::remove_cvref_t<Type>, float>;

    template <typename Type>
    concept numeric = nonBoolIntegral<Type> || floatingPoint<Type>;

    template <typename Type>
    concept stringAsAddress = std::is_pointer_v<std::remove_cvref_t<Type>> &&
                              std::same_as<std::remove_cv_t<std::remove_pointer_t<std::remove_cvref_t<Type>>>, char8_t>;

    template <typename Type>
    concept stringAsArray = std::is_array_v<std::remove_cvref_t<Type>> &&
                            std::same_as<std::remove_cv_t<std::remove_extent_t<std::remove_cvref_t<Type>>>, char8_t>;

    template <typename Type>
    concept stringAsAddressOrArray = stringAsAddress<Type> || stringAsArray<Type>;
}