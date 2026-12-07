// uientryview.h
//
// Copyright (c) 2019-2021 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#pragma once

#include <string>

#include "uiviewbase.h"

class UiEntryView : public UiViewBase
{
public:
  UiEntryView(const UiViewParams& p_Params);

  virtual void Draw();
  int GetEntryPosAt(int p_ScreenX, int p_ScreenY, const std::wstring& p_Input) const;

private:
  int m_CursX = 0;
  int m_CursY = 0;
  int m_YOffs = 0;
};
