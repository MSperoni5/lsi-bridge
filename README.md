![LSI Bridge](images/header.png)

# lsi-bridge

La DLL che collega GTA VI e FasterMP al nostro server. Serve per giocare su **Leonida Stories Italia**.

## Installazione

1. Scarica `lsi-bridge.dll` dall'[ultima release](https://github.com/MSperoni5/lsi-bridge/releases/latest).
2. A gioco chiuso, copiala in `mods\sixm-mods`, nella cartella del programma con cui avvii il gioco.

## Compilarla da soli

Facoltativo: il risultato è lo stesso file della release.

1. Installa i [Build Tools di Visual Studio 2022](https://aka.ms/vs/17/release/vs_BuildTools.exe) scegliendo **Sviluppo di applicazioni desktop con C++**.
2. Dalla [release](https://github.com/MSperoni5/lsi-bridge/releases/latest) scarica **Source code (zip)** ed estrailo.
3. Apri la cartella estratta, scrivi `cmd` nella barra dell'indirizzo e premi Invio.
4. Nella finestra che si apre scrivi:

   ```bat
   build.bat
   certutil -hashfile lsi-bridge.dll SHA256
   ```

5. Confronta il codice che esce con la riga `sha256` scritta nella release. Se è uguale, installa la DLL come sopra.

Se è diverso, il server non la accetta: di solito cambia la versione del compilatore. Quella giusta è nella riga `msvc` della release e si aggiunge dai **Singoli componenti** dell'installer.

## Licenza

[LICENSE](LICENSE). Progetto non affiliato a Rockstar Games né a FasterMP.
