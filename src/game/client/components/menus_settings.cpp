/* (c) Magnus Auvinen. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#include "menus.h"

#include <base/dbg.h>
#include <base/math.h>
#include <base/str.h>

#include <engine/graphics.h>
#include <engine/shared/config.h>

#include <game/client/components/menu_background.h>
#include <game/client/gameclient.h>
#include <game/client/ui.h>
#include <game/localization.h>

#include <algorithm>
#include <iterator>

void CMenus::SetNeedSendInfo()
{
	if(m_Dummy)
		m_NeedSendDummyinfo = true;
	else
		m_NeedSendinfo = true;
}

static bool s_CustomResolutionPending = false;
static double s_CustomResolutionPendingEnd = 0.0;
static int s_CustomResolutionPrevWidth = 1440;
static int s_CustomResolutionPrevHeight = 1080;
static bool s_CustomResolutionSyncInputs = true;
static CLineInputNumber s_CustomResolutionWidthInput;
static CLineInputNumber s_CustomResolutionHeightInput;

void CMenus::RenderSettings(CUIRect MainView)
{
	if(s_CustomResolutionPending)
	{
		const int WindowWidth = Graphics()->WindowWidth();
		const int WindowHeight = Graphics()->WindowHeight();
		const bool WindowSizeValid = WindowWidth > 0 && WindowHeight > 0;
		if(!g_Config.m_ClCustomResolution)
		{
			g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, 65536);
			g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, 65536);
			s_CustomResolutionPending = false;
			s_CustomResolutionSyncInputs = true;
		}
		else if(WindowSizeValid && Client()->LocalTime() >= s_CustomResolutionPendingEnd)
		{
			g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, WindowWidth);
			g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, WindowHeight);
			s_CustomResolutionPending = false;
			s_CustomResolutionSyncInputs = true;
		}
	}
	// render background
	CUIRect Button, TabBar, RestartBar;
	MainView.VSplitRight(120.0f, &MainView, &TabBar);
	MainView.Draw(ms_ColorTabbarActive, IGraphics::CORNER_B, 10.0f);
	MainView.Margin(20.0f, &MainView);

	const bool NeedRestart = m_NeedRestartGraphics || m_NeedRestartSound || m_NeedRestartUpdate;
	if(NeedRestart)
	{
		MainView.HSplitBottom(20.0f, &MainView, &RestartBar);
		MainView.HSplitBottom(10.0f, &MainView, nullptr);
	}

	TabBar.HSplitTop(50.0f, &Button, &TabBar);
	Button.Draw(ms_ColorTabbarActive, IGraphics::CORNER_BR, 10.0f);

	const char *apTabs[SETTINGS_LENGTH] = {
		Localize("Language"),
		Localize("General"),
		Localize("Player"),
		Client()->IsSixup() ? "Tee 0.7" : Localize("Tee"),
		Localize("Appearance"),
		Localize("Controls"),
		Localize("Graphics"),
		Localize("Sound"),
		Localize("DDNet"),
		Localize("Assets"),
		"Minimal",
		Localize("Credits")};
	static CButtonContainer s_aTabButtons[SETTINGS_LENGTH];

	for(int i = 0; i < SETTINGS_LENGTH; i++)
	{
		TabBar.HSplitTop(10.0f, nullptr, &TabBar);
		TabBar.HSplitTop(26.0f, &Button, &TabBar);
		if(DoButton_MenuTab(&s_aTabButtons[i], apTabs[i], g_Config.m_UiSettingsPage == i, &Button, IGraphics::CORNER_R, &m_aAnimatorsSettingsTab[i]))
			g_Config.m_UiSettingsPage = i;
	}

	if(g_Config.m_UiSettingsPage == SETTINGS_LANGUAGE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_LANGUAGE);
		RenderLanguageSettings(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_GENERAL)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_GENERAL);
		RenderSettingsGeneral(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_PLAYER)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_PLAYER);
		RenderSettingsPlayer(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_TEE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_TEE);
		if(Client()->IsSixup())
			RenderSettingsTee7(MainView);
		else
			RenderSettingsTee(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_APPEARANCE)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_APPEARANCE);
		RenderSettingsAppearance(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_CONTROLS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_CONTROLS);
		m_MenusSettingsControls.Render(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_GRAPHICS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_GRAPHICS);
		RenderSettingsGraphics(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_SOUND)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_SOUND);
		RenderSettingsSound(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_DDNET)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_DDNET);
		RenderSettingsDDNet(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_ASSETS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_ASSETS);
		RenderSettingsAssets(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_MINIMAL)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_ASSETS);
		RenderSettingsMinimal(MainView);
	}
	else if(g_Config.m_UiSettingsPage == SETTINGS_CREDITS)
	{
		GameClient()->m_MenuBackground.ChangePosition(CMenuBackground::POS_SETTINGS_CREDITS);
		RenderSettingsCredits(MainView);
	}
	else
	{
		dbg_assert_failed("ui_settings_page invalid");
	}

	if(NeedRestart)
	{
		CUIRect RestartWarning, RestartButton;
		RestartBar.VSplitRight(125.0f, &RestartWarning, &RestartButton);
		RestartWarning.VSplitRight(10.0f, &RestartWarning, nullptr);
		if(m_NeedRestartUpdate)
		{
			TextRender()->TextColor(1.0f, 0.4f, 0.4f, 1.0f);
			Ui()->DoLabel(&RestartWarning, Localize("DDNet Client needs to be restarted to complete update!"), 14.0f, TEXTALIGN_ML);
			TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
		}
		else
		{
			Ui()->DoLabel(&RestartWarning, Localize("You must restart the game for all settings to take effect."), 14.0f, TEXTALIGN_ML);
		}

		static CButtonContainer s_RestartButton;
		if(DoButton_Menu(&s_RestartButton, Localize("Restart"), 0, &RestartButton))
		{
			if(Client()->State() == IClient::STATE_ONLINE || GameClient()->Editor()->HasUnsavedData())
			{
				m_Popup = POPUP_RESTART;
			}
			else
			{
				Client()->Restart();
			}
		}
	}
}

void CMenus::RenderSettingsMinimal(CUIRect MainView)
{
	static constexpr float HeadlineHeight = 30.0f;
	static constexpr float HeadlineFontSize = 20.0f;
	static constexpr float MarginSmall = 5.0f;
	static constexpr float LineSize = 20.0f;

	MainView.VSplitLeft(MainView.w * 0.5f, &MainView, nullptr);

	CUIRect Button;
	Ui()->DoLabel_AutoLineSize(Localize("Input"), HeadlineFontSize, TEXTALIGN_ML, &MainView, HeadlineHeight);
	MainView.HSplitTop(MarginSmall, nullptr, &MainView);

	MainView.HSplitTop(LineSize, &Button, &MainView);
	if(DoButton_CheckBox(&g_Config.m_ClFastInput, Localize("Fast Input (reduced visual delay)"), g_Config.m_ClFastInput, &Button))
	{
		g_Config.m_ClFastInput ^= 1;
	}

	MainView.HSplitTop(LineSize, &Button, &MainView);
	Ui()->DoScrollbarOption(&g_Config.m_ClFastInputAmount, &g_Config.m_ClFastInputAmount, &Button, Localize("Amount"), 1, 40, &CUi::ms_LinearScrollbarScale, CUi::SCROLLBAR_OPTION_NOCLAMPVALUE, "ms");

	if(g_Config.m_ClFastInput)
	{
		MainView.HSplitTop(LineSize, &Button, &MainView);
		if(DoButton_CheckBox(&g_Config.m_ClFastInputOthers, Localize("Fast Input others"), g_Config.m_ClFastInputOthers, &Button))
		{
			g_Config.m_ClFastInputOthers ^= 1;
		}
	}

	MainView.HSplitTop(LineSize, &Button, &MainView);
	if(DoButton_CheckBox(&g_Config.m_ClSubTickAiming, Localize("Sub-Tick aiming"), g_Config.m_ClSubTickAiming, &Button))
	{
		g_Config.m_ClSubTickAiming ^= 1;
	}

	if(!g_Config.m_ClSubTickAiming)
	{
		MainView.HSplitTop(LineSize, &Button, &MainView);
		if(DoButton_CheckBox(&g_Config.m_ClFastInputRepredictHook, Localize("Repredict on mid-tick hook direction change (may lag)"), g_Config.m_ClFastInputRepredictHook, &Button))
		{
			g_Config.m_ClFastInputRepredictHook ^= 1;
		}
	}

	MainView.HSplitTop(20.0f, nullptr, &MainView);
	Ui()->DoLabel_AutoLineSize(Localize("Auto Reply"), HeadlineFontSize, TEXTALIGN_ML, &MainView, HeadlineHeight);
	MainView.HSplitTop(MarginSmall, nullptr, &MainView);

	MainView.HSplitTop(LineSize, &Button, &MainView);
	if(DoButton_CheckBox(&g_Config.m_ClAutoReplyMuted, Localize("Auto reply to muted players"), g_Config.m_ClAutoReplyMuted, &Button))
	{
		g_Config.m_ClAutoReplyMuted ^= 1;
	}

	MainView.HSplitTop(LineSize + MarginSmall, &Button, &MainView);
	if(g_Config.m_ClAutoReplyMuted)
	{
		Button.HSplitTop(MarginSmall, nullptr, &Button);
		static CLineInput s_MutedReply(g_Config.m_ClAutoReplyMutedMessage, sizeof(g_Config.m_ClAutoReplyMutedMessage));
		s_MutedReply.SetEmptyText(Localize("I have muted you"));
		Ui()->DoEditBox(&s_MutedReply, &Button, 12.0f);
	}
	MainView.HSplitTop(MarginSmall, nullptr, &MainView);

	MainView.HSplitTop(LineSize, &Button, &MainView);
	if(DoButton_CheckBox(&g_Config.m_ClAutoReplyMinimized, Localize("Auto reply when tabbed out"), g_Config.m_ClAutoReplyMinimized, &Button))
	{
		g_Config.m_ClAutoReplyMinimized ^= 1;
	}

	MainView.HSplitTop(LineSize + MarginSmall, &Button, &MainView);
	if(g_Config.m_ClAutoReplyMinimized)
	{
		Button.HSplitTop(MarginSmall, nullptr, &Button);
		static CLineInput s_MinimizedReply(g_Config.m_ClAutoReplyMinimizedMessage, sizeof(g_Config.m_ClAutoReplyMinimizedMessage));
		s_MinimizedReply.SetEmptyText(Localize("I am not tabbed in"));
		Ui()->DoEditBox(&s_MinimizedReply, &Button, 12.0f);
	}

	MainView.HSplitTop(20.0f, nullptr, &MainView);
	Ui()->DoLabel_AutoLineSize(Localize("Custom Resolution"), HeadlineFontSize, TEXTALIGN_ML, &MainView, HeadlineHeight);
	MainView.HSplitTop(MarginSmall, nullptr, &MainView);

	MainView.HSplitTop(LineSize, &Button, &MainView);
	if(DoButton_CheckBox(&g_Config.m_ClCustomResolution, Localize("Enable custom resolution"), g_Config.m_ClCustomResolution, &Button))
	{
		g_Config.m_ClCustomResolution ^= 1;
		if(g_Config.m_ClCustomResolution)
			s_CustomResolutionSyncInputs = true;
	}



	const int WindowWidth = Graphics()->WindowWidth();
	const int WindowHeight = Graphics()->WindowHeight();
	const bool WindowSizeValid = WindowWidth > 0 && WindowHeight > 0;
	const int RealWidth = std::max(1, WindowWidth);
	const int RealHeight = std::max(1, WindowHeight);
	if(s_CustomResolutionPending)
	{
		if(!g_Config.m_ClCustomResolution)
		{
			g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, 65536);
			g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, 65536);
			s_CustomResolutionPending = false;
			s_CustomResolutionSyncInputs = true;
		}
		else if(WindowSizeValid && Client()->LocalTime() >= s_CustomResolutionPendingEnd)
		{
			g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, WindowWidth);
			g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, WindowHeight);
			s_CustomResolutionPending = false;
			s_CustomResolutionSyncInputs = true;
		}
	}

	if(g_Config.m_ClCustomResolution)
	{

		auto StartCustomResolutionPreview = [&](int NewWidth, int NewHeight) {
			if(!WindowSizeValid)
				return;
			NewWidth = std::clamp(NewWidth, 1, WindowWidth);
			NewHeight = std::clamp(NewHeight, 1, WindowHeight);
			if(!s_CustomResolutionPending)
			{
				s_CustomResolutionPrevWidth = std::clamp(g_Config.m_ClCustomResolutionWidth, 1, WindowWidth);
				s_CustomResolutionPrevHeight = std::clamp(g_Config.m_ClCustomResolutionHeight, 1, WindowHeight);
			}
			g_Config.m_ClCustomResolutionWidth = NewWidth;
			g_Config.m_ClCustomResolutionHeight = NewHeight;
			s_CustomResolutionPending = true;
			s_CustomResolutionPendingEnd = Client()->LocalTime() + 10.0;
		};


		auto RenderResolutionInput = [&](const char *pLabel, CLineInputNumber *pInput, int &Value, int MaxValue, CUIRect *pSideButton = nullptr) {
			CUIRect Row, Label, EditBox;
			MainView.HSplitTop(LineSize + MarginSmall, &Row, &MainView);
			Row.HSplitTop(MarginSmall, nullptr, &Row);

			Row.VSplitLeft(90.0f, &Label, &Row);
			Ui()->DoLabel(&Label, pLabel, 12.0f, TEXTALIGN_ML);
			EditBox = Row;
			if(pSideButton != nullptr)
			{
				EditBox.VSplitRight(70.0f, &EditBox, pSideButton);
				EditBox.VSplitRight(MarginSmall, &EditBox, nullptr);
			}

			const bool WasActive = pInput->IsActive();

			Ui()->DoEditBox(pInput, &EditBox, 12.0f);

			if(WasActive && !pInput->IsActive())
			{
				int NewValue = Value;
				if(pInput->GetString()[0] != '\0')
					NewValue = pInput->GetInteger();
				NewValue = std::clamp(NewValue, 1, MaxValue);
				pInput->SetInteger(NewValue);
			}
		};
		if(s_CustomResolutionSyncInputs)
		{
			s_CustomResolutionWidthInput.SetInteger(g_Config.m_ClCustomResolutionWidth);
			s_CustomResolutionHeightInput.SetInteger(g_Config.m_ClCustomResolutionHeight);
			s_CustomResolutionSyncInputs = false;
		}

		RenderResolutionInput("Width", &s_CustomResolutionWidthInput, g_Config.m_ClCustomResolutionWidth, WindowWidth);
		CUIRect ApplyButton;
		RenderResolutionInput("Height", &s_CustomResolutionHeightInput, g_Config.m_ClCustomResolutionHeight, WindowHeight, &ApplyButton);
		static CButtonContainer s_ApplyButton;
		if(DoButton_Menu(&s_ApplyButton, Localize("Apply"), 0, &ApplyButton) && WindowSizeValid)
		{
			const int NewWidth = std::clamp(s_CustomResolutionWidthInput.GetString()[0] == '\0' ? g_Config.m_ClCustomResolutionWidth : s_CustomResolutionWidthInput.GetInteger(), 1, WindowWidth);
			const int NewHeight = std::clamp(s_CustomResolutionHeightInput.GetString()[0] == '\0' ? g_Config.m_ClCustomResolutionHeight : s_CustomResolutionHeightInput.GetInteger(), 1, WindowHeight);
			s_CustomResolutionWidthInput.SetInteger(NewWidth);
			s_CustomResolutionHeightInput.SetInteger(NewHeight);
			StartCustomResolutionPreview(NewWidth, NewHeight);
		}

		CUIRect PresetRow;
		MainView.HSplitTop(LineSize + MarginSmall, &PresetRow, &MainView);
		PresetRow.HSplitTop(MarginSmall, nullptr, &PresetRow);

		struct SPreset
		{
			const char *m_pLabel;
			int m_Numerator;
			int m_Denominator;
		};
		const SPreset aPresets[] = {
			{"4:3", 4, 3},
			{"16:10", 16, 10},
			{Localize("Native"), 0, 0},
		};
		static CButtonContainer s_aPresetButtons[std::size(aPresets)];
		const float PresetButtonWidth = (PresetRow.w - MarginSmall * (std::size(aPresets) - 1)) / std::size(aPresets);
		for(size_t PresetIndex = 0; PresetIndex < std::size(aPresets); ++PresetIndex)
		{
			CUIRect PresetButton;
			PresetRow.VSplitLeft(PresetButtonWidth, &PresetButton, &PresetRow);
			if(DoButton_Menu(&s_aPresetButtons[PresetIndex], aPresets[PresetIndex].m_pLabel, 0, &PresetButton) && WindowSizeValid)
			{
				int NewWidth = WindowWidth;
				int NewHeight = WindowHeight;
				if(aPresets[PresetIndex].m_Numerator != 0 && aPresets[PresetIndex].m_Denominator != 0)
				{
					NewHeight = WindowHeight;
					NewWidth = std::clamp((WindowHeight * aPresets[PresetIndex].m_Numerator + aPresets[PresetIndex].m_Denominator / 2) / aPresets[PresetIndex].m_Denominator, 1, WindowWidth);
				}
				s_CustomResolutionWidthInput.SetInteger(NewWidth);
				s_CustomResolutionHeightInput.SetInteger(NewHeight);
				StartCustomResolutionPreview(NewWidth, NewHeight);
			}
			if(PresetIndex + 1 < std::size(aPresets))
			{
				PresetRow.VSplitLeft(MarginSmall, nullptr, &PresetRow);
			}
		}

		if(s_CustomResolutionPending)
		{
			const int SecondsLeft = std::max(0, (int)(s_CustomResolutionPendingEnd - Client()->LocalTime() + 0.999));
			CUIRect Screen = *Ui()->Screen();
			Screen.Draw(ColorRGBA(0.0f, 0.0f, 0.0f, 0.45f), IGraphics::CORNER_NONE, 0.0f);

			CUIRect Dialog, Title, Message, Buttons, KeepButton, RevertButton;
			Screen.Margin((Screen.w - 320.0f) / 2.0f, &Dialog);
			Dialog.y = (Screen.h - 120.0f) / 2.0f;
			Dialog.h = 120.0f;
			Dialog.Draw(ColorRGBA(0.12f, 0.12f, 0.12f, 0.98f), IGraphics::CORNER_ALL, 8.0f);
			Dialog.Margin(10.0f, &Dialog);

			Dialog.HSplitTop(24.0f, &Title, &Dialog);
			Ui()->DoLabel(&Title, Localize("Apply custom resolution?"), 18.0f, TEXTALIGN_MC);
			Dialog.HSplitTop(8.0f, nullptr, &Dialog);
			Dialog.HSplitTop(20.0f, &Message, &Dialog);
			char aBuf[128];
			str_format(aBuf, sizeof(aBuf), "%s %ds", Localize("Reverting in"), SecondsLeft);
			Ui()->DoLabel(&Message, aBuf, 12.0f, TEXTALIGN_MC);
			Dialog.HSplitTop(12.0f, nullptr, &Dialog);
			Dialog.HSplitTop(LineSize, &Buttons, &Dialog);

			Buttons.VSplitMid(&RevertButton, &KeepButton, 10.0f);
			static CButtonContainer s_RevertButton;
			static CButtonContainer s_KeepButton;
			if(DoButton_Menu(&s_RevertButton, Localize("Revert"), 0, &RevertButton))
			{
				const int WindowWidth = Graphics()->WindowWidth();
				const int WindowHeight = Graphics()->WindowHeight();
				if(WindowWidth > 0 && WindowHeight > 0)
				{
					g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, WindowWidth);
					g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, WindowHeight);
				}
				else
				{
					g_Config.m_ClCustomResolutionWidth = std::clamp(s_CustomResolutionPrevWidth, 1, 65536);
					g_Config.m_ClCustomResolutionHeight = std::clamp(s_CustomResolutionPrevHeight, 1, 65536);
				}
				s_CustomResolutionWidthInput.SetInteger(g_Config.m_ClCustomResolutionWidth);
				s_CustomResolutionHeightInput.SetInteger(g_Config.m_ClCustomResolutionHeight);
				s_CustomResolutionPending = false;
			}
			if(DoButton_Menu(&s_KeepButton, Localize("Keep"), 0, &KeepButton))
			{
				s_CustomResolutionPending = false;
			}
		}
	}
}

bool CMenus::RenderHslaScrollbars(CUIRect *pRect, unsigned int *pColor, bool Alpha, float DarkestLight)
{
	const unsigned PrevPackedColor = *pColor;
	ColorHSLA Color(*pColor, Alpha);
	const ColorHSLA OriginalColor = Color;
	const char *apLabels[] = {Localize("Hue"), Localize("Sat."), Localize("Lht."), Localize("Alpha")};
	const float SizePerEntry = 20.0f;
	const float MarginPerEntry = 5.0f;
	const float PreviewMargin = 2.5f;
	const float PreviewHeight = 40.0f + 2 * PreviewMargin;
	const float OffY = (SizePerEntry + MarginPerEntry) * (3 + (Alpha ? 1 : 0)) - PreviewHeight;

	CUIRect Preview;
	pRect->VSplitLeft(PreviewHeight, &Preview, pRect);
	Preview.HSplitTop(OffY / 2.0f, nullptr, &Preview);
	Preview.HSplitTop(PreviewHeight, &Preview, nullptr);

	Preview.Draw(ColorRGBA(0.15f, 0.15f, 0.15f, 1.0f), IGraphics::CORNER_ALL, 4.0f + PreviewMargin);
	Preview.Margin(PreviewMargin, &Preview);
	Preview.Draw(color_cast<ColorRGBA>(Color.UnclampLighting(DarkestLight)), IGraphics::CORNER_ALL, 4.0f + PreviewMargin);

	auto &&RenderHueRect = [&](CUIRect *pColorRect) {
		float CurXOff = pColorRect->x;
		const float SizeColor = pColorRect->w / 6;

		// red to yellow
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(1, 0, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		// yellow to green
		CurXOff += SizeColor;
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 1, 0, 1),
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(1, 1, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// green to turquoise
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 1, 0, 1),
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 1, 0, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// turquoise to blue
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 1, 1, 1),
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(0, 1, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// blue to purple
		{
			Graphics()->SetColor4(
				ColorRGBA(0, 0, 1, 1),
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(0, 0, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}

		CurXOff += SizeColor;
		// purple to red
		{
			Graphics()->SetColor4(
				ColorRGBA(1, 0, 1, 1),
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 0, 0, 1),
				ColorRGBA(1, 0, 1, 1));

			IGraphics::CFreeformItem Freeform(
				CurXOff, pColorRect->y,
				CurXOff + SizeColor, pColorRect->y,
				CurXOff, pColorRect->y + pColorRect->h,
				CurXOff + SizeColor, pColorRect->y + pColorRect->h);
			Graphics()->QuadsDrawFreeform(&Freeform, 1);
		}
	};

	auto &&RenderSaturationRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColor) {
		ColorHSLA LeftColor = color_cast<ColorHSLA>(CurColor);
		ColorHSLA RightColor = color_cast<ColorHSLA>(CurColor);

		LeftColor.s = 0.0f;
		RightColor.s = 1.0f;

		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(LeftColor);
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(RightColor);

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	auto &&RenderLightingRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColor) {
		ColorHSLA LeftColor = color_cast<ColorHSLA>(CurColor);
		ColorHSLA RightColor = color_cast<ColorHSLA>(CurColor);

		LeftColor.l = DarkestLight;
		RightColor.l = 1.0f;

		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(LeftColor);
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(RightColor);

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	auto &&RenderAlphaRect = [&](CUIRect *pColorRect, const ColorRGBA &CurColorFull) {
		const ColorRGBA LeftColorRGBA = color_cast<ColorRGBA>(color_cast<ColorHSLA>(CurColorFull).WithAlpha(0.0f));
		const ColorRGBA RightColorRGBA = color_cast<ColorRGBA>(color_cast<ColorHSLA>(CurColorFull).WithAlpha(1.0f));

		Graphics()->SetColor4(LeftColorRGBA, RightColorRGBA, RightColorRGBA, LeftColorRGBA);

		IGraphics::CFreeformItem Freeform(
			pColorRect->x, pColorRect->y,
			pColorRect->x + pColorRect->w, pColorRect->y,
			pColorRect->x, pColorRect->y + pColorRect->h,
			pColorRect->x + pColorRect->w, pColorRect->y + pColorRect->h);
		Graphics()->QuadsDrawFreeform(&Freeform, 1);
	};

	for(int i = 0; i < 3 + Alpha; i++)
	{
		CUIRect Button, Label;
		pRect->HSplitTop(SizePerEntry, &Button, pRect);
		pRect->HSplitTop(MarginPerEntry, nullptr, pRect);
		Button.VSplitLeft(140.0f, &Label, &Button);
		Label.VMargin(10.0f, &Label);

		Button.Draw(ColorRGBA(0.15f, 0.15f, 0.15f, 1.0f), IGraphics::CORNER_ALL, 1.0f);

		CUIRect Rail;
		Button.Margin(2.0f, &Rail);

		char aBuf[32];

		// Hue
		if(i == 0)
			str_format(aBuf, sizeof(aBuf), "%s: %.1f° (%03d)", apLabels[i], Color[i] * 360.0f, round_to_int(Color[i] * 255.0f));
		// Lht
		else if(i == 2)
		{
			// handle internal light clamping, see `UnclampLighting`
			float Lht = DarkestLight + Color[i] * (1.0f - DarkestLight);
			str_format(aBuf, sizeof(aBuf), "%s: %.1f%% (%03d)", apLabels[i], Lht * 100.0f, round_to_int(Color[i] * 255.0f));
		}
		// Sat and Alpha
		else
			str_format(aBuf, sizeof(aBuf), "%s: %.1f%% (%03d)", apLabels[i], Color[i] * 100.0f, round_to_int(Color[i] * 255.0f));
		Ui()->DoLabel(&Label, aBuf, 12.0f, TEXTALIGN_ML);

		ColorRGBA HandleColor;
		Graphics()->TextureClear();
		Graphics()->TrianglesBegin();
		if(i == 0)
		{
			RenderHueRect(&Rail);
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, 1.0f, 0.5f, 1.0f));
		}
		else if(i == 1)
		{
			RenderSaturationRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, 1.0f, 0.5f, 1.0f)));
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, 0.5f, 1.0f));
		}
		else if(i == 2)
		{
			RenderLightingRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, 0.5f, 1.0f)));
			HandleColor = color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, Color.l, 1.0f).UnclampLighting(DarkestLight));
		}
		else if(i == 3)
		{
			RenderAlphaRect(&Rail, color_cast<ColorRGBA>(ColorHSLA(Color.h, Color.s, Color.l, 1.0f).UnclampLighting(DarkestLight)));
			HandleColor = color_cast<ColorRGBA>(Color.UnclampLighting(DarkestLight));
		}
		Graphics()->TrianglesEnd();

		Color[i] = Ui()->DoScrollbarH(&((char *)pColor)[i], &Button, Color[i], &HandleColor);
	}

	if(OriginalColor != Color)
	{
		*pColor = Color.Pack(Alpha);
	}
	return PrevPackedColor != *pColor;
}
