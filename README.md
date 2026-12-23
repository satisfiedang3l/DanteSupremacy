<div align="center">

<h3>Dante Supremacy <sup>SSS</sup></h3>

<img width="498" alt="Dante" src="https://c.tenor.com/Ttn2HfrxGbUAAAAd/tenor.gif" />

<p><b>DMC3 HD Collection trainer & save editor</b></p>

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


