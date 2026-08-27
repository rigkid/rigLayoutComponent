#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Layout data pack â€” master / facing / visual styles / frame chain.
 */
class rigLayoutComponent : public IPack {
  public:
	rigLayoutComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
