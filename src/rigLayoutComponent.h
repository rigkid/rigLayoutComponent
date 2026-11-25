#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Layout data pack - master / facing / visual styles / frame chain / book binding.
 */
class rigLayoutComponent : public IPack {
  public:
	rigLayoutComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
