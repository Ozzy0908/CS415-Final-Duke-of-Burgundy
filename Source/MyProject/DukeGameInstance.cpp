#include "DukeGameInstance.h"
#include "DukeSaveGame.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Styling/AppStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Text/STextBlock.h"

const FString UDukeGameInstance::SaveSlot = TEXT("DukeOfBurgundy_Save");

namespace DukeMenu
{
    enum class EPage : uint8 { Main, Settings, Credits, QuitConfirm };

    class SMainMenu final : public SCompoundWidget
    {
    public:
        SLATE_BEGIN_ARGS(SMainMenu) {}
        SLATE_END_ARGS()

        void Construct(const FArguments&, UDukeGameInstance* InGameInstance)
        {
            GameInstance = InGameInstance;
            Page = EPage::Main;
            Rebuild();
        }

        virtual bool SupportsKeyboardFocus() const override { return true; }

    private:
        TWeakObjectPtr<UDukeGameInstance> GameInstance;
        EPage Page = EPage::Main;

        static FSlateColor Gold() { return FLinearColor(0.86f, 0.70f, 0.34f, 1.0f); }
        static FSlateColor Ivory() { return FLinearColor(0.93f, 0.90f, 0.82f, 1.0f); }
        static FSlateFontInfo Font(const FName& Style, float Size)
        {
            FSlateFontInfo Result = FAppStyle::GetFontStyle(Style);
            Result.Size = Size;
            return Result;
        }

        TSharedRef<SWidget> MenuButton(const FText& Label, FOnClicked Click, bool bEnabled = true)
        {
            return SNew(SBox).WidthOverride(330.f).HeightOverride(48.f).Padding(FMargin(0, 4))
                [SNew(SButton).IsEnabled(bEnabled).HAlign(HAlign_Center).VAlign(VAlign_Center).OnClicked(Click)
                    [SNew(STextBlock).Text(Label).Font(Font(FName("NormalFontBold"), 18)).ColorAndOpacity(Ivory())]];
        }

        void Rebuild()
        {
            TSharedRef<SVerticalBox> Panel = SNew(SVerticalBox);
            Panel->AddSlot().AutoHeight().Padding(0, 0, 0, 6)
                [SNew(STextBlock).Text(FText::FromString(TEXT("DUKE OF BURGUNDY"))).Font(Font(FName("NormalFontBold"), 36)).ColorAndOpacity(Gold())];
            Panel->AddSlot().AutoHeight().Padding(0, 0, 0, 30)
                [SNew(STextBlock).Text(FText::FromString(TEXT("A TALE BOUND BY TIME"))).Font(Font(FName("NormalFont"), 15)).ColorAndOpacity(Ivory())];

            if (Page == EPage::Main)
            {
                const bool bHasSave = GameInstance.IsValid() && GameInstance->HasSaveGame();
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("NEW GAME")), FOnClicked::CreateSP(this, &SMainMenu::NewGame))];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("CONTINUE")), FOnClicked::CreateSP(this, &SMainMenu::Continue), bHasSave)];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("SETTINGS")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::Settings))];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("CREDITS")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::Credits))];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("QUIT")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::QuitConfirm))];
            }
            else if (Page == EPage::Settings)
            {
                Panel->AddSlot().AutoHeight().Padding(0, 10, 0, 24)[SNew(STextBlock).Text(FText::FromString(TEXT("SETTINGS\n\nAudio, display, and control options will be added here."))).AutoWrapText(true).WrapTextAt(430.f).ColorAndOpacity(Ivory())];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("BACK")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::Main))];
            }
            else if (Page == EPage::Credits)
            {
                Panel->AddSlot().AutoHeight().Padding(0, 10, 0, 24)[SNew(STextBlock).Text(FText::FromString(TEXT("CREDITS\n\nCS 415 Final Project\nDuke of Burgundy Team"))).ColorAndOpacity(Ivory())];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("BACK")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::Main))];
            }
            else
            {
                Panel->AddSlot().AutoHeight().Padding(0, 10, 0, 20)[SNew(STextBlock).Text(FText::FromString(TEXT("QUIT GAME?\nUnsaved progress may be lost."))).ColorAndOpacity(Ivory())];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("YES, QUIT")), FOnClicked::CreateSP(this, &SMainMenu::Quit))];
                Panel->AddSlot().AutoHeight()[MenuButton(FText::FromString(TEXT("CANCEL")), FOnClicked::CreateSP(this, &SMainMenu::OpenPage, EPage::Main))];
            }

            ChildSlot
            [SNew(SOverlay)
                + SOverlay::Slot()[SNew(SBorder).BorderBackgroundColor(FLinearColor(0.015f, 0.02f, 0.035f, 0.98f))]
                + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(FMargin(110, 40))
                    [SNew(SBorder).Padding(FMargin(34)).BorderBackgroundColor(FLinearColor(0.06f, 0.045f, 0.055f, 0.96f))[Panel]]];
        }

        FReply NewGame() { if (GameInstance.IsValid()) GameInstance->StartNewGame(); return FReply::Handled(); }
        FReply Continue() { if (GameInstance.IsValid()) GameInstance->ContinueGame(); return FReply::Handled(); }
        FReply Quit() { if (GameInstance.IsValid()) GameInstance->RequestQuit(); return FReply::Handled(); }
        FReply OpenPage(EPage NewPage) { Page = NewPage; Rebuild(); return FReply::Handled(); }
    };
}

void UDukeGameInstance::StartGameInstance()
{
    Super::StartGameInstance();
}

void UDukeGameInstance::OnStart()
{
    Super::OnStart();
    if (FParse::Param(FCommandLine::Get(), TEXT("DukeMenuSmokeTest")))
    {
        RunSmokeTest();
        return;
    }
    ShowMainMenu();
}

void UDukeGameInstance::RunSmokeTest()
{
    static const FString TestSlot = TEXT("DukeOfBurgundy_Automation");
    ShowMainMenu();
    UDukeSaveGame* Created = Cast<UDukeSaveGame>(UGameplayStatics::CreateSaveGameObject(UDukeSaveGame::StaticClass()));
    const FString CurrentMap = GetWorld() ? GetWorld()->GetOutermost()->GetName() : FString();
    bool bPassed = MenuWidget.IsValid() && Created != nullptr && CurrentMap.Contains(TEXT("L_MainMenu"));
    if (Created)
    {
        Created->MapPackageName = TEXT("/Game/VisualNovelLevels/L_VisualNovel");
        bPassed = UGameplayStatics::SaveGameToSlot(Created, TestSlot, 0);
        const UDukeSaveGame* Loaded = Cast<UDukeSaveGame>(UGameplayStatics::LoadGameFromSlot(TestSlot, 0));
        bPassed = bPassed && Loaded && Loaded->MapPackageName == Created->MapPackageName;
    }
    UGameplayStatics::DeleteGameInSlot(TestSlot, 0);
    UE_LOG(LogTemp, Display, TEXT("DUKE_MENU_SMOKE_TEST: %s (startup map: %s)"), bPassed ? TEXT("PASS") : TEXT("FAIL"), *CurrentMap);
    FPlatformMisc::RequestExitWithStatus(true, bPassed ? 0 : 1);
}

void UDukeGameInstance::ShowMainMenu()
{
    if (MenuWidget.IsValid()) return;
    if (!GetGameViewportClient())
    {
        UE_LOG(LogTemp, Error, TEXT("Main menu was not shown because the game viewport is unavailable."));
        return;
    }
    TSharedRef<DukeMenu::SMainMenu> NewMenu = SNew(DukeMenu::SMainMenu, this);
    MenuWidget = NewMenu;
    GetGameViewportClient()->AddViewportWidgetContent(NewMenu, 10000);
    UE_LOG(LogTemp, Display, TEXT("Duke main menu added to the game viewport."));
    if (APlayerController* PC = GetFirstLocalPlayerController())
    {
        PC->SetShowMouseCursor(true);
        FInputModeUIOnly Mode;
        Mode.SetWidgetToFocus(NewMenu);
        PC->SetInputMode(Mode);
        PC->SetPause(true);
    }
}

void UDukeGameInstance::HideMainMenu()
{
    if (MenuWidget.IsValid() && GetGameViewportClient()) GetGameViewportClient()->RemoveViewportWidgetContent(MenuWidget.ToSharedRef());
    MenuWidget.Reset();
    if (APlayerController* PC = GetFirstLocalPlayerController())
    {
        PC->SetPause(false);
        PC->SetShowMouseCursor(false);
        PC->SetInputMode(FInputModeGameOnly());
    }
}

bool UDukeGameInstance::HasSaveGame() const
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlot, 0);
}

void UDukeGameInstance::StartNewGame()
{
    UDukeSaveGame* Save = Cast<UDukeSaveGame>(UGameplayStatics::CreateSaveGameObject(UDukeSaveGame::StaticClass()));
    if (!Save) return;
    Save->MapPackageName = TEXT("/Game/VisualNovelLevels/L_VisualNovel");
    Save->SavedAt = FDateTime::Now();
    if (!UGameplayStatics::SaveGameToSlot(Save, SaveSlot, 0))
    {
        UE_LOG(LogTemp, Error, TEXT("Unable to create save slot '%s'; New Game was not started."), *SaveSlot);
        return;
    }
    HideMainMenu();
    UGameplayStatics::OpenLevel(this, FName(*Save->MapPackageName));
}

void UDukeGameInstance::ContinueGame()
{
    const UDukeSaveGame* Save = Cast<UDukeSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot, 0));
    if (!Save || Save->MapPackageName.IsEmpty()) return;
    const FString Map = Save->MapPackageName;
    HideMainMenu();
    UGameplayStatics::OpenLevel(this, FName(*Map));
}

void UDukeGameInstance::RequestQuit()
{
    UKismetSystemLibrary::QuitGame(this, GetFirstLocalPlayerController(), EQuitPreference::Quit, false);
}

void UDukeGameInstance::Shutdown()
{
    MenuWidget.Reset();
    Super::Shutdown();
}
