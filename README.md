<div align="center">

<h1>Dante Supremacy</h1>

<img width="498" height="236" alt="68747470733a2f2f692e70696e696d672e636f6d2f31323030782f36632f61332f32322f36636133323261363931373936316164373163386462623138303861363966622e6a7067 1" src="https://c.tenor.com/Ttn2HfrxGbUAAAAd/tenor.gif" />

</div>

A DMC3 HD Collection trainer - save editor in C++.

- Max Red Orbs, Vital Star S, Vital Star L, Holy Water and health
- Apply all cheat codes to your save file

### How it works ?
The trainer follows a pointer chain from `dmc3.exe` to find your Red Orbs and items on any save,
then writes the new values using the Windows API `WriteProcessMemory`.
Health uses fixed addresses.

The save editor patches specific bytes in `dmc3.sav`, and makes a backup (`dmc3.satisfied`) next to it first.

### Compile
- Download the project and open it using Visual Studio 2022
- Build it as **Release x64**

### Note
Nothing serious here, just some shit i made out of boredom. The code isn't that good,
so don't treat it as a reference.

### Licesnse
This project is licensed under the [Apache 2.0 license](https://github.com/satisfiedang3l/Dante-Supremacy/blob/main/LICENSE).

----

**Made by [@Satisf1edang3l](https://github.com/satisfiedang3l) .**


