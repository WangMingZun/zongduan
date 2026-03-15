; Cherry Studio C++ 安装脚本
; CherryStudioCpp-Setup.nsi

; 定义常量
!define APPNAME "Cherry Studio C++"
!define COMPANYNAME "Cherry Studio"
!define DESCRIPTION "Full-featured AI Desktop Application with Automation"
!define VERSIONMAJOR 1
!define VERSIONMINOR 0
!define VERSIONBUILD 0

; 设置默认安装目录
InstallDir $PROGRAMFILES64\CherryStudioCpp

; 设置安装程序输出文件
OutFile "CherryStudioCpp-Setup.exe"

; 设置窗口标题
Name "${APPNAME}"
Caption "${APPNAME} 安装程序"

; 设置安装程序的图标
!define MUI_ICON "${NSISDIR}\Contrib\Graphics\Icons\modern-install.ico"
!define MUI_UNICON "${NSISDIR}\Contrib\Graphics\Icons\modern-uninstall.ico"

; 包含MUI2界面
!include "MUI2.nsh"

; 定义页面
!define MUI_WELCOME_PAGE
!define MUI_LICENSE_PAGE
!define MUI_DIRECTORY_PAGE
!define MUI_COMPONENTS_PAGE
!define MUI_FINISH_PAGE

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "LICENSE.txt"  ; 您需要提供许可证文件
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

; 定义卸载页面
!define MUI_UNPAGE_WELCOME
!define MUI_UNPAGE_CONFIRM
!define MUI_UNPAGE_INSTFILES
!define MUI_UNPAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

; 语言
!insertmacro MUI_LANGUAGE "SimpChinese"

; 安装程序初始化
Section "Cherry Studio C++" SecMain
  SectionIn RO
  
  ; 设置输出路径
  SetOutPath "$INSTDIR"
  
  ; 添加主程序文件
  File "..\build_test\Release\CherryStudioCppDemo.exe"
  
  ; 添加资源文件
  SetOutPath "$INSTDIR\resources"
  File "..\resources\models.json"
  File "..\resources\i18n.json"
  
  ; 创建开始菜单快捷方式
  CreateDirectory "$SMPROGRAMS\${APPNAME}"
  CreateShortCut "$SMPROGRAMS\${APPNAME}\${APPNAME}.lnk" "$INSTDIR\CherryStudioCppDemo.exe" "" "$INSTDIR\CherryStudioCppDemo.exe" 0
  CreateShortCut "$SMPROGRAMS\${APPNAME}\卸载.lnk" "$INSTDIR\Uninstall.exe" "" "$INSTDIR\Uninstall.exe" 0
  
  ; 创建桌面快捷方式
  CreateShortCut "$DESKTOP\${APPNAME}.lnk" "$INSTDIR\CherryStudioCppDemo.exe" "" "$INSTDIR\CherryStudioCppDemo.exe" 0
  
  ; 写入卸载信息到注册表
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayName" "${APPNAME}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayIcon" "$INSTDIR\CherryStudioCppDemo.exe,0"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "DisplayVersion" "${VERSIONMAJOR}.${VERSIONMINOR}.${VERSIONBUILD}"
  WriteRegStr HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp" "Publisher" "${COMPANYNAME}"
  
  ; 创建卸载程序
  WriteUninstaller "$INSTDIR\Uninstall.exe"
SectionEnd

; 创建开始菜单文件夹
SectionGroup /e "开始菜单" SecStartMenu
  Section "创建开始菜单" SecStartMenuMain
    ; 已在主安装部分创建
  SectionEnd
SectionGroupEnd

; 安装所需权限
RequestExecutionLevel admin

; 卸载程序
Section "Uninstall"
  ; 删除安装的文件
  Delete "$INSTDIR\CherryStudioCppDemo.exe"
  Delete "$INSTDIR\Uninstall.exe"
  
  ; 删除资源文件夹
  Delete "$INSTDIR\resources\models.json"
  Delete "$INSTDIR\resources\i18n.json"
  RMDir "$INSTDIR\resources"
  
  ; 删除文件夹
  RMDir "$INSTDIR"
  
  ; 删除开始菜单快捷方式
  Delete "$SMPROGRAMS\${APPNAME}\*.*"
  RMDir "$SMPROGRAMS\${APPNAME}"
  
  ; 删除桌面快捷方式
  Delete "$DESKTOP\${APPNAME}.lnk"
  
  ; 从注册表删除卸载信息
  DeleteRegKey HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CherryStudioCpp"
SectionEnd

; 安装完成后运行程序
SectionEnd