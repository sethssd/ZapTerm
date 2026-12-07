// uihelpview.h
//
// Copyright (c) 2019-2024 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#pragma once

#include <string>
#include <vector>

#include "uiviewbase.h"

class UiHelpView : public UiViewBase
{
public:
  struct HelpItemDef
  {
    std::string func;
    std::wstring label;
  };

  struct HelpClickTarget
  {
    int xStart = 0;
    int xEnd = 0;
    std::string func;
  };

  struct HelpPage
  {
    std::wstring text;
    std::vector<HelpClickTarget> targets;
  };

  UiHelpView(const UiViewParams& p_Params);

  virtual void Draw();
  std::string GetFuncAtX(int p_X) const;

private:
  static std::vector<HelpPage> GetHelpViews(const int p_MaxW, const std::vector<HelpItemDef>& p_HelpItems,
                                            const HelpItemDef& p_OtherHelpItem);
  static void AppendHelpItem(const std::string& p_Func, const std::string& p_Desc,
                             std::vector<HelpItemDef>& p_HelpItems);
  static std::string GetKeyDisplay(const std::string& p_Func);

private:
  std::vector<HelpClickTarget> m_ActiveTargets;
};
