#define MyAppName "Setlist Queue"
#define MyAppVersion "1.5.0"
#define MyAppPublisher "Marcelo Gesualdi (Metamúsica)"
#define MyAppURL "https://github.com/gesumarcelo-collab/Setlist-Queue"
#define MyAppSupportURL "https://ko-fi.com/canalmetamusica"
#define MyAppDll "SetlistQueue.dll"

[Setup]
AppId={{8F3B6D2C-4E19-4B8A-9C51-7A2E6F0D1B44}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} v{#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppSupportURL}
AppUpdatesURL={#MyAppURL}/releases
DefaultDirName={commondocs}\Gig Performer\Extensions
AppendDefaultDirName=no
DisableProgramGroupPage=yes
DirExistsWarning=no
UsePreviousAppDir=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
LicenseFile=..\LICENSE.md
OutputDir=..\build\out
OutputBaseFilename=SetlistQueue-Setup-v{#MyAppVersion}
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName={#MyAppName} (Gig Performer Extension)
UninstallDisplayIcon={app}\{#MyAppDll}
CloseApplications=yes
RestartApplications=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "portuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[CustomMessages]
english.RemoveSettingsPrompt=Do you also want to remove your saved settings and custom lists?%n(%APPDATA%\SetlistQueue)
portuguese.RemoveSettingsPrompt=Deseja também remover suas configurações e listas salvas?%n(%APPDATA%\SetlistQueue)
spanish.RemoveSettingsPrompt=¿También deseas eliminar tus configuraciones y listas guardadas?%n(%APPDATA%\SetlistQueue)
english.FinishHint=Restart Gig Performer and open Extensions -> Setlist Queue.
portuguese.FinishHint=Reinicie o Gig Performer e abra Extensions -> Setlist Queue.
spanish.FinishHint=Reinicia Gig Performer y abre Extensions -> Setlist Queue.

[Files]
Source: "..\build\out\{#MyAppDll}"; DestDir: "{app}"; Flags: ignoreversion

[UninstallDelete]
Type: files; Name: "{app}\{#MyAppDll}"

[Code]
procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
var
  SettingsDir: String;
begin
  if CurUninstallStep = usPostUninstall then
  begin
    SettingsDir := ExpandConstant('{userappdata}\SetlistQueue');
    if DirExists(SettingsDir) then
    begin
      if MsgBox(CustomMessage('RemoveSettingsPrompt'), mbConfirmation, MB_YESNO or MB_DEFBUTTON2) = IDYES then
      begin
        DelTree(SettingsDir, True, True, True);
      end;
    end;
  end;
end;

procedure CurPageChanged(CurPageID: Integer);
begin
  if CurPageID = wpFinished then
  begin
    WizardForm.FinishedLabel.Caption := WizardForm.FinishedLabel.Caption + #13#10 + #13#10 + CustomMessage('FinishHint');
  end;
end;
