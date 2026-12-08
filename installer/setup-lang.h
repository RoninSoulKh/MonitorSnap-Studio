/* Built-in translations, English / Ukrainian / German / Polish. */
#define LANG_COUNT 4
static int language=0;
static const W *const languageNames[LANG_COUNT]={T("English"),T("Українська"),T("Deutsch"),T("Polski")};
static const W *const translations[][LANG_COUNT]={
 {T("Enter a full folder path on a local drive."), T("Вкажи повний шлях до папки на локальному диску."), T("Gib einen vollständigen Ordnerpfad auf einem lokalen Laufwerk ein."), T("Wpisz pełną ścieżkę folderu na dysku lokalnym.")},
 {T("Choose folder for MonitorSnap Studio"), T("Вибери папку для MonitorSnap Studio"), T("Ordner für MonitorSnap Studio wählen"), T("Wybierz folder dla MonitorSnap Studio")},
 {T("Close MonitorSnap from its system tray menu, then try again."), T("Закрий MonitorSnap через меню системного трею та повтори дію."), T("MonitorSnap über das Infobereich-Menü schließen und erneut versuchen."), T("Zamknij MonitorSnap z menu zasobnika i spróbuj ponownie.")},
 {T("Move installation to the new folder? Old program files will be removed; captures and settings will stay."), T("Перенести встановлення до нової папки? Попередні файли програми буде прибрано, знімки й налаштування залишаться."), T("Installation in den neuen Ordner verschieben? Alte Programmdateien werden entfernt; Aufnahmen und Einstellungen bleiben erhalten."), T("Przenieść instalację do nowego folderu? Stare pliki programu zostaną usunięte; zrzuty i ustawienia pozostaną.")},
 {T("The selected folder already contains MonitorSnap.exe or Uninstall.exe. Choose a different folder."), T("У вибраній папці вже є MonitorSnap.exe або Uninstall.exe. Обери іншу папку."), T("Der Ordner enthält bereits MonitorSnap.exe oder Uninstall.exe. Wähle einen anderen Ordner."), T("Wybrany folder zawiera już MonitorSnap.exe lub Uninstall.exe. Wybierz inny folder.")},
 {T("Installing…"), T("Встановлення…"), T("Installation läuft…"), T("Instalowanie…")},
 {T("Not completed. Check permissions."), T("Не завершено. Перевір права доступу."), T("Nicht abgeschlossen. Zugriffsrechte prüfen."), T("Nie ukończono. Sprawdź uprawnienia.")},
 {T("Installation could not finish. Choose a writable folder or try again."), T("Не вдалося завершити встановлення. Обери доступну для запису папку або повтори спробу."), T("Installation fehlgeschlagen. Beschreibbaren Ordner wählen oder erneut versuchen."), T("Nie udało się ukończyć instalacji. Wybierz folder z prawem zapisu lub spróbuj ponownie.")},
 {T("✓  Installation complete. You're ready!"), T("✓  Встановлено успішно. Все готово!"), T("✓  Installation abgeschlossen. Alles bereit!"), T("✓  Instalacja zakończona. Gotowe!")},
 {T("Done"), T("Готово"), T("Fertig"), T("Gotowe")},
 {T("Uninstall MonitorSnap Studio? Captures, videos and settings will be kept."), T("Видалити MonitorSnap Studio? Знімки, відео й налаштування залишаться."), T("MonitorSnap Studio deinstallieren? Aufnahmen, Videos und Einstellungen bleiben erhalten."), T("Odinstalować MonitorSnap Studio? Zrzuty, filmy i ustawienia pozostaną.")},
 {T("Could not create temporary file."), T("Не вдалося створити тимчасовий файл."), T("Temporäre Datei konnte nicht erstellt werden."), T("Nie udało się utworzyć pliku tymczasowego.")},
 {T("Could not prepare uninstallation."), T("Не вдалося підготувати видалення."), T("Deinstallation konnte nicht vorbereitet werden."), T("Nie udało się przygotować odinstalowania.")},
 {T("Could not start uninstallation."), T("Не вдалося запустити видалення."), T("Deinstallation konnte nicht gestartet werden."), T("Nie udało się rozpocząć odinstalowania.")},
 {T("MonitorSnap Studio removed. Captures and settings were kept."), T("MonitorSnap Studio видалено. Знімки та налаштування залишено."), T("MonitorSnap Studio entfernt. Aufnahmen und Einstellungen wurden behalten."), T("Usunięto MonitorSnap Studio. Zachowano zrzuty i ustawienia.")},
 {T("Could not remove the app. Close it and try again."), T("Не вдалося видалити програму. Закрий її та повтори."), T("App konnte nicht entfernt werden. Schließe sie und versuche es erneut."), T("Nie udało się usunąć aplikacji. Zamknij ją i spróbuj ponownie.")},
 {T("Installation not found or folder has changed."), T("Встановлення не знайдене або папка змінилась."), T("Installation nicht gefunden oder Ordner geändert."), T("Nie znaleziono instalacji lub folder został zmieniony.")},
 {T("MonitorSnap Studio · Setup"), T("MonitorSnap Studio · Встановлення"), T("MonitorSnap Studio · Installation"), T("MonitorSnap Studio · Instalator")},
 {T("Install MonitorSnap"), T("Встановлення MonitorSnap"), T("MonitorSnap installieren"), T("Zainstaluj MonitorSnap")},
 {T("Version " MS_VERSION " · Windows x64 · current user"), T("Версія " MS_VERSION " · Windows x64 · поточний користувач"), T("Version " MS_VERSION " · Windows x64 · aktueller Benutzer"), T("Wersja " MS_VERSION " · Windows x64 · bieżący użytkownik")},
 {T("Installation path"), T("Шлях встановлення"), T("Installationspfad"), T("Ścieżka instalacji")},
 {T("Browse…"), T("Огляд…"), T("Durchsuchen…"), T("Przeglądaj…")},
 {T("Create desktop shortcut"), T("Створити ярлик на робочому столі"), T("Desktopverknüpfung erstellen"), T("Utwórz skrót na pulpicie")},
 {T("Start with Windows (system tray)"), T("Запускати разом із Windows (у треї)"), T("Mit Windows starten (Infobereich)"), T("Uruchamiaj z Windows (zasobnik)")},
 {T("Launch after installation"), T("Запустити після встановлення"), T("Nach Installation starten"), T("Uruchom po instalacji")},
 {T("Ready to install"), T("Готово до встановлення"), T("Bereit zur Installation"), T("Gotowe do instalacji")},
 {T("Install"), T("Встановити"), T("Installieren"), T("Zainstaluj")},
 {T("← Back"), T("← Назад"), T("← Zurück"), T("← Wstecz")},
};
static const W* tr(int id){return translations[id][language>=0&&language<LANG_COUNT?language:0];}
