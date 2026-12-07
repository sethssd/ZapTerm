// uistatusview.h
//
// Copyright (c) 2019-2021 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#pragma once

#include <string>
#include <vector>

#include "uiviewbase.h"

class UiStatusView : public UiViewBase
{
public:
  struct StatusButton
  {
    int xStart = 0;
    int xEnd = 0;
    std::string action;
  };

  UiStatusView(const UiViewParams& p_Params);

  virtual void Draw();
  std::string GetActionAtX(int p_X) const;

private:
  std::vector<StatusButton> m_Buttons;
};
