// uimessagedialog.cpp
//
// Copyright (c) 2019-2026 Kristofer Berggren
// All rights reserved.
//
// nchat is distributed under the MIT license, see LICENSE for details.

#include "uimessagedialog.h"

#include "apputil.h"
#include "numutil.h"
#include "strutil.h"
#include "timeutil.h"
#include "uicolorconfig.h"
#include "uicontroller.h"
#include "uikeyconfig.h"
#include "uimodel.h"
#include "uiview.h"

UiMessageDialog::UiMessageDialog(const UiDialogParams& p_Params, const std::string& p_Message)
  : UiDialog(p_Params)
  , m_Message(p_Message)
{
  m_Model->SetMessageDialogActive(true);
  m_Model->Draw();
  curs_set(0);
}

UiMessageDialog::~UiMessageDialog()
{
  m_Model->SetMessageDialogActive(false);
}

bool UiMessageDialog::Run()
{
  Draw();
  while (m_Running && !AppUtil::IsTerminateRequested())
  {
    wint_t key = UiController::GetKey(50);
    if (key != 0)
    {
      KeyHandler(key);
    }
  }
  return m_Result;
}

void UiMessageDialog::KeyHandler(wint_t p_Key)
{
  static wint_t keyCancel = UiKeyConfig::GetKey("cancel");
  static wint_t keyQuit = UiKeyConfig::GetKey("quit");
  static wint_t keyOtherCommandsHelp = UiKeyConfig::GetKey("other_commands_help");
  static wint_t keyOk = UiKeyConfig::GetKey("ok");
  static wint_t keyTerminalFocusIn = UiKeyConfig::GetKey("terminal_focus_in");
  static wint_t keyTerminalFocusOut = UiKeyConfig::GetKey("terminal_focus_out");
  static wint_t keyTerminalResize = UiKeyConfig::GetKey("terminal_resize");
  static wint_t keyMouse = UiKeyConfig::GetKeyCode("KEY_MOUSE");

  bool isDirty = true;
  if (p_Key == keyMouse)
  {
    MEVENT mevent;
    if (getmouse(&mevent) != OK) return;

    const bool isLeft = (mevent.bstate & (BUTTON1_PRESSED | BUTTON1_CLICKED | BUTTON1_DOUBLE_CLICKED)) != 0;
    if (isLeft)
    {
      std::string helpFunc = m_Model->GetHelpFuncAt(mevent.x, mevent.y);
      if (!helpFunc.empty())
      {
        int mapped = UiKeyConfig::GetKey(helpFunc);
        if (mapped > 0)
        {
          KeyHandler(static_cast<wint_t>(mapped));
        }
        return;
      }

      if ((m_BtnY >= 0) && (mevent.y == (m_Y + m_BtnY)))
      {
        int relX = mevent.x - m_X;
        if ((relX >= m_OkXStart) && (relX < m_OkXEnd))
        {
          m_Result = true;
          m_Running = false;
        }
        else if ((relX >= m_CancelXStart) && (relX < m_CancelXEnd))
        {
          m_Result = false;
          m_Running = false;
        }
        else
        {
          isDirty = false;
        }
      }
      else if ((mevent.x < (m_X - 2)) || (mevent.x >= (m_X + m_W + 2)) ||
               (mevent.y < (m_Y - 1)) || (mevent.y >= (m_Y + m_H + 1)))
      {
        m_Result = false;
        m_Running = false;
      }
      else
      {
        isDirty = false;
      }
    }
    else
    {
      isDirty = false;
    }
  }
  else if (p_Key == keyTerminalResize)
  {
    Cleanup();
    m_Model->SetHelpOffset(0);
    m_Model->ReinitView();
    m_Model->Draw();
    curs_set(0);
    Init();
  }
  else if (p_Key == keyTerminalFocusIn)
  {
    m_Model->SetTerminalActive(true);
  }
  else if (p_Key == keyTerminalFocusOut)
  {
    m_Model->SetTerminalActive(false);
  }
  else if (p_Key == keyCancel)
  {
    m_Result = false;
    m_Running = false;
  }
  else if (p_Key == keyQuit)
  {
    m_Result = false;
    m_Running = false;
  }
  else if (p_Key == keyOk)
  {
    m_Result = true;
    m_Running = false;
  }
  else if (p_Key == keyOtherCommandsHelp)
  {
    m_Model->SetHelpOffset(m_Model->GetHelpOffset() + 1);
    m_Model->Draw();
    curs_set(0);
  }
  else
  {
    isDirty = false;
  }

  if (isDirty)
  {
    Draw();
  }
}

void UiMessageDialog::Draw()
{
  static int colorPair = UiColorConfig::GetColorPair("dialog_color");
  static int attribute = UiColorConfig::GetAttribute("dialog_attr");

  werase(m_Win);
  wbkgd(m_Win, colorPair | ' ');
  wattron(m_Win, attribute | colorPair);

  std::vector<std::wstring> wlines;
  wlines = StrUtil::WordWrap(StrUtil::ToWString(m_Message), m_W, false, false, false, 2);

  for (int i = 0; i < std::min(m_H - 2, (int)wlines.size()); ++i)
  {
    const std::wstring& wdisp = wlines.at(i);
    int w = std::min((int)wdisp.size(), m_W);
    int x = std::max(0, ((m_W - w) / 2));
    mvwaddnwstr(m_Win, i + 1, x, wdisp.c_str(), w);
  }

  m_BtnY = -1;
  if (m_H >= 2)
  {
    const std::wstring okBtn = L"[ OK ]";
    const std::wstring cancelBtn = L"[ Cancelar ]";
    const int okW = StrUtil::WStringWidth(okBtn);
    const int cancelW = StrUtil::WStringWidth(cancelBtn);
    const int gap = 3;
    const int totalW = okW + gap + cancelW;
    if (m_W >= totalW)
    {
      m_BtnY = m_H - 1;
      m_OkXStart = (m_W - totalW) / 2;
      m_OkXEnd = m_OkXStart + okW;
      m_CancelXStart = m_OkXEnd + gap;
      m_CancelXEnd = m_CancelXStart + cancelW;

      wattron(m_Win, A_BOLD);
      mvwaddnwstr(m_Win, m_BtnY, m_OkXStart, okBtn.c_str(), okBtn.size());
      wattroff(m_Win, A_BOLD);
      mvwaddnwstr(m_Win, m_BtnY, m_CancelXStart, cancelBtn.c_str(), cancelBtn.size());
    }
  }

  wattroff(m_Win, attribute | colorPair);
  wrefresh(m_Win);
}
