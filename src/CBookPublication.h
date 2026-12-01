#pragma once

/**
 * @file
 * @brief Page count and product form. Data only.
 * @details Speaks `pageCount` and `productForm` on `rig.book.publication`.
 * `pageCount` 0 means unset; cover maths then use the document page count.
 */

#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Extent fields cover spine maths read from `rig.book.publication`.
 */
struct CBookPublication {
	unsigned pageCount = 0;
	/// 0 hardcover, 1 paperback, 2 ebook, 3 audiobook, 4 other (publication enum).
	int productForm = 1;
	/// Printer signature multiple (0 = none, else 4 / 8 / 16). Host field;
	/// RigWorks draft — optional so older files stay valid.
	unsigned signature = 0;

	std::vector<sProp> GetProperties() {
		static const char* const kForm[] = {"hardcover", "paperback", "ebook", "audiobook",
											"other"};
		return {{0, "Page Count", EPT_UINT, &pageCount},
				{1, "Product Form", EPT_ENUM, &productForm, kForm, 5},
				{2, "Signature", EPT_UINT, &signature}};
	}
};

} // namespace ecs
} // namespace rigkit
