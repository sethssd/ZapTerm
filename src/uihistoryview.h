// uihistoryview.h
//
// Copyright (c) 2019-2023 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#pragma once

#include <string>
#include <vector>

#include "uiviewbase.h"

class UiHistoryView : public UiViewBase
{
public:
  struct HistoryRowHit
  {
    int msgOffset = -1;
    bool isAttachment = false;
    bool isLink = false;
  };

  UiHistoryView(const UiViewParams& p_Params);
  virtual ~UiHistoryView();

  virtual void Draw();
  int GetHistoryShowCount();
  bool GetHitAtY(int p_ScreenY, int& p_MsgOffset, bool& p_IsAttachment, bool& p_IsLink) const;

private:
  std::string GetTimeString(int64_t p_TimeSent);

private:
  WINDOW* m_PaddedWin = nullptr;
  int m_PaddedH = 0;
  int m_PaddedW = 0;
  int m_HistoryShowCount = 0;
  std::vector<HistoryRowHit> m_RowHits;
};
