#define AppExe Payload + "\ToneCoil.exe"
#define PluginDir Payload + "\ToneCoil.vst3"
#define PluginExe PluginDir + "\Contents\x86_64-win\ToneCoil.vst3"
#define PluginPath "{commoncf64}\VST3\ToneCoil.vst3"

#if GetStringFileInfo(AppExe, "ProductVersion") != AppVersion
  #error Standalone version does not match the project version
#endif
#if GetStringFileInfo(PluginExe, "ProductVersion") != AppVersion
  #error VST3 version does not match the project version
#endif

[Setup]
AppId={{9877B4F8-E7B7-4B70-987E-38276195DCF3}
AppName=ToneCoil Offline
AppVersion={#AppVersion}
AppPublisher=Balochi Daniel
AppPublisherURL=https://github.com/danrey-bilo/ToneCoil
AppUpdatesURL=https://github.com/danrey-bilo/ToneCoil/releases
VersionInfoVersion={#AppVersion}
VersionInfoDescription=ToneCoil Setup
SetupIconFile={#PluginDir}\Plugin.ico
MinVersion=10.0
ArchitecturesAllowed=x64os
ArchitecturesInstallIn64BitMode=x64os
#if VER >= EncodeVer(7, 0, 0)
SetupArchitecture=x64
#endif
PrivilegesRequired=admin
DefaultDirName={autopf64}\ToneCoil Offline
DisableDirPage=yes
DisableProgramGroupPage=yes
LicenseFile={#Payload}\Notices\LICENSE
OutputManifestFile=manifest.tsv
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
RestartApplications=no

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "ru"; MessagesFile: "compiler:Languages\Russian.isl"

[CustomMessages]
en.Full=App and VST3 plug-in
ru.Full=Приложение и плагин VST3
en.Custom=Choose what to install
ru.Custom=Выбор компонентов
en.Standalone=Standalone app
ru.Standalone=Отдельное приложение
en.Plugin=VST3 plug-in for recording software
ru.Plugin=Плагин VST3 для записи музыки
en.SelectOne=Choose at least one component.
ru.SelectOne=Выберите хотя бы один компонент.
en.ExistingPlugin=ToneCoil VST3 is already installed by another version. Go back and uncheck VST3 to install the app alone, or remove the older plug-in before continuing.
ru.ExistingPlugin=Уже установлен другой плагин ToneCoil VST3. Вернитесь назад и снимите отметку VST3, чтобы установить только приложение, или сначала удалите прежний плагин.
en.ExistingApp=There is another copy of ToneCoil in the destination folder. Move it before continuing.
ru.ExistingApp=В папке установки уже есть другая копия ToneCoil. Перед установкой переместите её в другую папку.

[Types]
Name: "full"; Description: "{cm:Full}"
Name: "custom"; Description: "{cm:Custom}"; Flags: iscustom

[Components]
Name: "app"; Description: "{cm:Standalone}"; Types: full
Name: "vst3"; Description: "{cm:Plugin}"; Types: full

[Dirs]
Name: "{#PluginPath}"; Attribs: system; Components: vst3

[Files]
Source: "{#Payload}\Notices\*"; DestDir: "{app}\Notices"; Flags: recursesubdirs ignoreversion
Source: "{#AppExe}"; DestDir: "{app}"; Components: app; Flags: ignoreversion
Source: "{#PluginExe}"; DestDir: "{#PluginPath}\Contents\x86_64-win"; Components: vst3; Flags: ignoreversion
Source: "{#PluginDir}\Contents\Resources\moduleinfo.json"; DestDir: "{#PluginPath}\Contents\Resources"; Components: vst3; Flags: ignoreversion
Source: "{#PluginDir}\Plugin.ico"; DestDir: "{#PluginPath}"; Components: vst3; Flags: ignoreversion
Source: "{#PluginDir}\desktop.ini"; DestDir: "{#PluginPath}"; Attribs: system; Components: vst3; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\ToneCoil Offline"; Filename: "{app}\ToneCoil.exe"; WorkingDir: "{app}"; Components: app

[Code]
function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Plugin: String;
begin
  Result := '';
  Plugin := ExpandConstant('{#PluginPath}');
  if not (WizardIsComponentSelected('app') or WizardIsComponentSelected('vst3')) then
    Result := CustomMessage('SelectOne')
  else if WizardIsComponentSelected('app') and FileExists(ExpandConstant('{app}\ToneCoil.exe'))
      and (GetPreviousData('InstalledApp', '') <> '1') then
    Result := CustomMessage('ExistingApp')
  else if WizardIsComponentSelected('vst3') and (FileExists(Plugin) or DirExists(Plugin))
      and (GetPreviousData('InstalledVST3', '') <> '1') then
    Result := CustomMessage('ExistingPlugin');
end;

procedure RegisterPreviousData(PreviousDataKey: Integer);
begin
  if WizardIsComponentSelected('app') or (GetPreviousData('InstalledApp', '') = '1') then
    SetPreviousData(PreviousDataKey, 'InstalledApp', '1');
  if WizardIsComponentSelected('vst3') or (GetPreviousData('InstalledVST3', '') = '1') then
    SetPreviousData(PreviousDataKey, 'InstalledVST3', '1');
end;
