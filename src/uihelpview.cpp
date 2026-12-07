// uihelpview.cpp
//
// Copyright (c) 2019-2026 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#include "uihelpview.h"

#include <algorithm>

#include "strutil.h"
#include "uicolorconfig.h"
#include "uiconfig.h"
#include "uikeyconfig.h"
#include "uimodel.h"

UiHelpView::UiHelpView(const UiViewParams& p_Params)
  : UiViewBase(p_Params)
{
}

void UiHelpView::Draw()
{
  if (!m_Enabled || !m_Dirty) return;
  m_Dirty = false;

  curs_set(0);

  static HelpItemDef otherHelpItem = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("other_commands_help", "OtherCmd", helpItems);
    return !helpItems.empty() ? helpItems.at(0) : HelpItemDef();
  }();

  static std::vector<HelpItemDef> listDialogHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("ok", "Select", helpItems);
    AppendHelpItem("cancel", "Cancel", helpItems);
    AppendHelpItem("abc", "AddFiltr", helpItems);
    AppendHelpItem("backspace", "DelFiltr", helpItems);
    return helpItems;
  }();

  static std::vector<HelpItemDef> fileListDialogHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("ok", "Select", helpItems);
    AppendHelpItem("cancel", "Cancel", helpItems);
    AppendHelpItem("abc", "AddFiltr", helpItems);
    AppendHelpItem("backspace", "DelFiltr", helpItems);
    AppendHelpItem("left", "Parent", helpItems);
    return helpItems;
  }();

  static std::vector<HelpItemDef> messageDialogHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("ok", "OK", helpItems);
    AppendHelpItem("cancel", "Cancel", helpItems);
    return helpItems;
  }();

  static std::vector<HelpItemDef> editMessageHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("send_msg", "Save", helpItems);
    AppendHelpItem("cancel", "Cancel", helpItems);
    return helpItems;
  }();

  static std::vector<HelpItemDef> mainPreHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("send_msg", "SendMsg", helpItems);
    AppendHelpItem("next_chat", "NextChat", helpItems);
    AppendHelpItem("unread_chat", "JumpUnrd", helpItems);

    AppendHelpItem("select_emoji", "AddEmoji", helpItems);
    AppendHelpItem("goto_chat", "GotoChat", helpItems);
    AppendHelpItem("transfer", "SendFile", helpItems);
    AppendHelpItem("quit", "Quit", helpItems);

    return helpItems;
  }();

  static std::vector<HelpItemDef> mainPostHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("ext_edit", "ExtEdit", helpItems);
    AppendHelpItem("ext_call", "ExtCall", helpItems);
    AppendHelpItem("find", "Find", helpItems);
    AppendHelpItem("find_next", "FindNext", helpItems);
    AppendHelpItem("select_contact", "AddrBook", helpItems);
    AppendHelpItem("select_mention", "Mention", helpItems);
    AppendHelpItem("spell", "ExtSpell", helpItems);
    AppendHelpItem("auto_compose", "AutoComp", helpItems);
    AppendHelpItem("decrease_list_width", "DecListW", helpItems);
    AppendHelpItem("increase_list_width", "IncListW", helpItems);

    AppendHelpItem("cut", "Cut", helpItems);
    AppendHelpItem("copy", "Copy", helpItems);
    AppendHelpItem("paste", "Paste", helpItems);

    AppendHelpItem("toggle_emoji", "TgEmoji", helpItems);
    AppendHelpItem("toggle_list", "TgList", helpItems);
    AppendHelpItem("toggle_top", "TgTop", helpItems);
    AppendHelpItem("toggle_help", "TgHelp", helpItems);

    return helpItems;
  }();

  static std::vector<HelpItemDef> mainSelectHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    AppendHelpItem("send_msg", "Reply", helpItems);
    AppendHelpItem("react", "React", helpItems);
    AppendHelpItem("open", "OpenFile", helpItems);
    AppendHelpItem("save", "SaveFile", helpItems);
    AppendHelpItem("open_link", "OpenLink", helpItems);
    AppendHelpItem("edit_msg", "EditMsg", helpItems);
    AppendHelpItem("delete_msg", "DelMsg", helpItems);
    AppendHelpItem("forward_msg", "FwdMsg", helpItems);
    AppendHelpItem("copy", "Copy", helpItems);
    AppendHelpItem("jump_quoted", "JumpQuoted", helpItems);
    AppendHelpItem("open_msg", "ExtView", helpItems);
    AppendHelpItem("up", "PrevMsg", helpItems);
    AppendHelpItem("down", "NextMsg", helpItems);

    helpItems.insert(std::end(helpItems), std::begin(mainPreHelpItems), std::end(mainPreHelpItems));
    helpItems.insert(std::end(helpItems), std::begin(mainPostHelpItems), std::end(mainPostHelpItems));
    return helpItems;
  }();

  static std::vector<HelpItemDef> mainDefaultHelpItems = []()
  {
    std::vector<HelpItemDef> helpItems;
    helpItems.insert(std::end(helpItems), std::begin(mainPreHelpItems), std::end(mainPreHelpItems));

    AppendHelpItem("up", "SelectMsg", helpItems);
    AppendHelpItem("delete_chat", "DelChat", helpItems);
    AppendHelpItem("archive_chat", "ArcChat", helpItems);
    AppendHelpItem("pin", "Pin", helpItems);

    helpItems.insert(std::end(helpItems), std::begin(mainPostHelpItems), std::end(mainPostHelpItems));
    return helpItems;
  }();

  static std::vector<HelpPage> listDialogHelpViews;
  static std::vector<HelpPage> fileListDialogHelpViews;
  static std::vector<HelpPage> messageDialogHelpViews;
  static std::vector<HelpPage> editMessageHelpViews;
  static std::vector<HelpPage> selectHelpViews;
  static std::vector<HelpPage> defaultHelpViews;

  static int prevW = 0;
  if (m_W != prevW)
  {
    prevW = m_W;

    const int maxW = m_W - 2;
    listDialogHelpViews = GetHelpViews(maxW, listDialogHelpItems, otherHelpItem);
    fileListDialogHelpViews = GetHelpViews(maxW, fileListDialogHelpItems, otherHelpItem);
    messageDialogHelpViews = GetHelpViews(maxW, messageDialogHelpItems, otherHelpItem);
    editMessageHelpViews = GetHelpViews(maxW, editMessageHelpItems, otherHelpItem);
    selectHelpViews = GetHelpViews(maxW, mainSelectHelpItems, otherHelpItem);
    defaultHelpViews = GetHelpViews(maxW, mainDefaultHelpItems, otherHelpItem);
  }

  static int colorPair = UiColorConfig::GetColorPair("help_color");
  static int attribute = UiColorConfig::GetAttribute("help_attr");

  werase(m_Win);
  wbkgd(m_Win, attribute | colorPair | ' ');
  wattron(m_Win, attribute | colorPair);

  const HelpPage* page = nullptr;
  if (m_Model->GetFileListDialogActiveLocked())
  {
    page = &fileListDialogHelpViews.at(m_Model->GetHelpOffsetLocked() % fileListDialogHelpViews.size());
  }
  else if (m_Model->GetListDialogActiveLocked())
  {
    page = &listDialogHelpViews.at(m_Model->GetHelpOffsetLocked() % listDialogHelpViews.size());
  }
  else if (m_Model->GetMessageDialogActiveLocked())
  {
    page = &messageDialogHelpViews.at(m_Model->GetHelpOffsetLocked() % messageDialogHelpViews.size());
  }
  else if (m_Model->GetEditMessageActiveLocked())
  {
    page = &editMessageHelpViews.at(m_Model->GetHelpOffsetLocked() % editMessageHelpViews.size());
  }
  else if (m_Model->GetSelectMessageActiveLocked())
  {
    page = &selectHelpViews.at(m_Model->GetHelpOffsetLocked() % selectHelpViews.size());
  }
  else
  {
    page = &defaultHelpViews.at(m_Model->GetHelpOffsetLocked() % defaultHelpViews.size());
  }

  m_ActiveTargets = page->targets;
  std::wstring wstr = L" " + page->text;
  wstr += std::wstring(std::max(m_W - (int)wstr.size(), 0), L' ');
  mvwaddnwstr(m_Win, 0, 0, wstr.c_str(), std::min((int)wstr.size(), m_W));

  wattroff(m_Win, attribute | colorPair);
  wrefresh(m_Win);
}

std::string UiHelpView::GetFuncAtX(int p_X) const
{
  if (!m_Enabled) return "";

  for (const auto& target : m_ActiveTargets)
  {
    if ((p_X >= target.xStart) && (p_X < target.xEnd))
    {
      return target.func;
    }
  }

  return "";
}

std::vector<UiHelpView::HelpPage> UiHelpView::GetHelpViews(const int p_MaxW,
                                                           const std::vector<HelpItemDef>& p_HelpItems,
                                                           const HelpItemDef& p_OtherHelpItem)
{
  const std::wstring sep = L" | ";
  const int sepW = StrUtil::WStringWidth(sep);
  const std::wstring otherSuffix = !p_OtherHelpItem.label.empty() ? (sep + p_OtherHelpItem.label) : std::wstring();
  const int otherSuffixW = StrUtil::WStringWidth(otherSuffix);
  const int otherItemW = StrUtil::WStringWidth(p_OtherHelpItem.label);

  auto buildPage = [&](const std::vector<HelpItemDef>& p_Items, bool p_AppendOther)
  {
    HelpPage page;
    int curX = 1; // leading space in Draw()
    for (size_t i = 0; i < p_Items.size(); ++i)
    {
      if (i > 0)
      {
        page.text += sep;
        curX += sepW;
      }

      const int w = StrUtil::WStringWidth(p_Items.at(i).label);
      page.text += p_Items.at(i).label;
      if (!p_Items.at(i).func.empty() && (p_Items.at(i).func != "abc"))
      {
        page.targets.push_back({ curX, curX + w, p_Items.at(i).func });
      }
      curX += w;
    }

    if (p_AppendOther && !p_OtherHelpItem.label.empty())
    {
      page.text += sep;
      curX += sepW;
      page.text += p_OtherHelpItem.label;
      page.targets.push_back({ curX, curX + otherItemW, p_OtherHelpItem.func });
    }

    return page;
  };

  std::vector<HelpPage> helpViews;
  HelpPage fullPage = buildPage(p_HelpItems, false);
  if (StrUtil::WStringWidth(fullPage.text) <= p_MaxW)
  {
    helpViews.push_back(fullPage);
  }
  else
  {
    std::vector<HelpItemDef> curItems;
    int curWidth = 0;
    for (int i = 0; i < (int)p_HelpItems.size(); ++i)
    {
      const int itemW = StrUtil::WStringWidth(p_HelpItems.at(i).label);
      if (curItems.empty())
      {
        curItems.push_back(p_HelpItems.at(i));
        curWidth = itemW;
      }
      else
      {
        if ((curWidth + sepW + itemW + otherSuffixW) < p_MaxW)
        {
          curItems.push_back(p_HelpItems.at(i));
          curWidth += sepW + itemW;
        }
        else
        {
          helpViews.push_back(buildPage(curItems, true));
          curItems.clear();
          curItems.push_back(p_HelpItems.at(i));
          curWidth = itemW;
        }
      }
    }

    if (!curItems.empty())
    {
      helpViews.push_back(buildPage(curItems, true));
    }
  }

  return helpViews;
}

void UiHelpView::AppendHelpItem(const std::string& p_Func, const std::string& p_Desc,
                                std::vector<HelpItemDef>& p_HelpItems)
{
  const std::string keyDisplay = GetKeyDisplay(p_Func);
  if (!keyDisplay.empty())
  {
    const std::string helpItem = keyDisplay + " " + p_Desc;
    p_HelpItems.push_back({ p_Func, StrUtil::ToWString(helpItem) });
  }
}

std::string UiHelpView::GetKeyDisplay(const std::string& p_Func)
{
  if (p_Func == "abc") return "abc";

  const std::string keyName = UiKeyConfig::GetStr(p_Func);
  if ((keyName.size() == 9) && (keyName >= "KEY_CTRLA") && (keyName <= "KEY_CTRLZ"))
  {
    static const std::string helpPrefixCtrl = UiConfig::GetStr("help_prefix_ctrl");
    return helpPrefixCtrl + keyName.substr(8, 1);
  }
  else if (std::count(keyName.begin(), keyName.end(), '\\') == 2)
  {
    const std::string keyStr = StrUtil::StrFromOct(keyName);
    if ((keyStr.size() == 2) && (keyStr.at(0) == '\33') && StrUtil::IsValidTextKey(keyStr.at(1)))
    {
      static const std::string helpPrefixMeta = UiConfig::GetStr("help_prefix_meta");
      return helpPrefixMeta + keyStr.substr(1);
    }
  }
  else if (keyName == "KEY_RETURN")
  {
    return "\xe2\x8f\x8e";
  }
  else if (keyName == "KEY_TAB")
  {
    return "Tab";
  }
  else if (keyName == "KEY_BTAB")
  {
    return "STab";
  }
  else if (keyName == "KEY_UP")
  {
    return "\xe2\x86\x91";
  }
  else if (keyName == "KEY_DOWN")
  {
    return "\xe2\x86\x93";
  }
  else if (keyName == "KEY_LEFT")
  {
    return "\xe2\x86\x90";
  }
  else if (keyName == "KEY_RIGHT")
  {
    return "\xe2\x86\x92";
  }
  else if (keyName == "KEY_BACKSPACE")
  {
    return "\xe2\x8c\xab";
  }

  return "";
}
