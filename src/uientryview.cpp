// uientryview.cpp
//
// Copyright (c) 2019-2025 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#include "uientryview.h"

#include <algorithm>
#include <cstdlib>
#include <limits>

#include "strutil.h"
#include "uicolorconfig.h"
#include "uimodel.h"

UiEntryView::UiEntryView(const UiViewParams& p_Params)
  : UiViewBase(p_Params)
{
}

void UiEntryView::Draw()
{
  if (!m_Enabled) return;

  if (!m_Dirty)
  {
    wmove(m_Win, m_CursY, m_CursX);
    wrefresh(m_Win);
    return;
  }

  m_Dirty = false;

  curs_set(0);

  std::wstring input = m_Model->GetEntryStrLocked();
  const int inputPos = m_Model->GetEntryPosLocked();
  std::wstring line;
  std::vector<std::wstring> lines;
  int cx = 0;
  int cy = 0;
  lines = StrUtil::WordWrap(input, m_W, false, false, false, 2, inputPos, cy, cx);

  static int colorPair = UiColorConfig::GetColorPair("entry_color");
  static int attribute = UiColorConfig::GetAttribute("entry_attr");

  werase(m_Win);
  wbkgd(m_Win, attribute | colorPair | ' ');
  wattron(m_Win, attribute | colorPair);

  int yoffs = (cy < (m_H - 1)) ? 0 : (cy - (m_H - 1));
  m_YOffs = yoffs;

  for (int i = 0; i < m_H; ++i)
  {
    if ((i + yoffs) < (int)lines.size())
    {
      line = lines.at(i + yoffs).c_str();
      line.erase(std::remove(line.begin(), line.end(), EMOJI_PAD), line.end());
      mvwaddwstr(m_Win, i, 0, line.c_str());
    }
  }

  wattroff(m_Win, attribute | colorPair);

  m_CursX = cx;
  m_CursY = (cy - yoffs);

  wmove(m_Win, m_CursY, m_CursX);
  wrefresh(m_Win);
}

int UiEntryView::GetEntryPosAt(int p_ScreenX, int p_ScreenY, const std::wstring& p_Input) const
{
  if (!m_Enabled || p_Input.empty()) return 0;

  int targetRow = (p_ScreenY - m_Y) + m_YOffs;
  int targetCol = std::max(0, p_ScreenX - m_X);

  int bestPos = static_cast<int>(p_Input.size());
  int bestDist = std::numeric_limits<int>::max();
  for (int pos = 0; pos <= static_cast<int>(p_Input.size()); ++pos)
  {
    if ((pos < static_cast<int>(p_Input.size())) && (p_Input.at(pos) == static_cast<wchar_t>(EMOJI_PAD)))
    {
      continue;
    }

    int cy = 0;
    int cx = 0;
    StrUtil::WordWrap(p_Input, m_W, false, false, false, 2, pos, cy, cx);
    int dist = std::abs(cy - targetRow) * 10000 + std::abs(cx - targetCol);
    if (dist < bestDist)
    {
      bestDist = dist;
      bestPos = pos;
      if (dist == 0) break;
    }
  }

  return bestPos;
}
