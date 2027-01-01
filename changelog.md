## v0.2.0-beta.12
**Added**

- advanced follow trigger targets to group label shenanigans

**Removed**

- disabled better select all for now since its dumb and needs a rework

**Fixed**

- make double click edit object a bit nicer to use
- link controls showing for some reason when enabling noclip in playtest
- more default object options init fixes whats new
- removed some unnecessary profanity
- better edit menu flip x/y buttons
- scale shortcuts with tinker
- trigger type boxes with scaled triggers
- group label shenanigans with some triggers
- some keybinds affecting playtest when they shouldnt

**Internal**

- some code cleanup

## v0.2.0-beta.11
**Fixed**

- better select all screwing up button callbacks in edit tools

## v0.2.0-beta.10
**Fixed**

- flood fill crash with teleportals
- auto setup startpos (and fix default object options hook prio)
- update object label properly with silly keybinds
- more default object options stuff

## v0.2.0-beta.9
**Added**

- scribble !
- auto edit text to shenanigans
- keybinds to switch toolbar tab (ctrl+left/right)
- ignore damage in playtest fix

**Fixed**

- prolly optimized better layers a bit
- selection utils grid size
- better scale with tinker
- better find object find target mayb
- prolly made trigger indicators faster cuz i was doing something dumb before
- buttons duplicating when disabling flood fill

**Internal**

- cleaned up better edit menu and default object options code a lil bit
- some c++23 ranges shenanigans (i pwomise it isnt vibecode i js learned i could do this and i think its cool)

## v0.2.0-beta.8
**Changed**

- settings popup search ui a bit

**Fixed**

- trigger indicators only selected
- hide stuff not toggling properly
- features technically not disabling properly in general even tho it hasnt rly caused any problems
- some visual bugs in settings popup

**Removed**

- allow shift change modes cuz rob apparently does that now !

## v0.2.0-beta.7
**Fixed**

- small step fix lol

## v0.2.0-beta.6
**Added**

- some new feature logos that are hand drawn :3
- small step clearing inputs fix
- change z layer/editor layer keybind

**Fixed**

- mayb a crash with better find object
- shift change modes not working with view tab
- made disabling better layers a lil nicer with tinker

**Internal**

- added more krita files to repo

## v0.2.0-beta.5
**Fixed**

- crash disabling better layers fr fr (hopefully)
- better find object on disabling properly

## v0.2.0-beta.4
**Fixed**

- crash disabling better layers (hopefully)
- crash disabling editor time

**Internal**

- refactored better layers making it far less hacky ~~(prolly cleared ur save data oops)~~

## v0.2.0-beta.3
**Fixed**

- crash disabling better editor menu with dpad enabled
- better layers layer locking visuals

## v0.2.0-beta.2
**Added**

- some qol to copy paste obj strings

**Fixed**

- changelog straight up just lying
- mayb fixed smth with preview object
- keyframes with default object options

**Changed**

- visual tweaks to context menu (pls let lmk how to make it look better i still think it looks bad)

## v0.2.0-beta.1 (fuck semver fr)
2.2091 support

**Added**

- mobile support again
- trigger id search
- some dependencies
- keybind info to contributing.md
- moved some hackier stuff to a new shenanigans feature
- better find object feature
- hide stuff feature
- a couple things to better fit into 2.2091
- more customization for context menu (it has nearly 70 settings now mayb i should come up with a better system for this)
- custom fonts for setting menu (kmskmskmskmskmskmskms)

**Changed**

- renamed object tab icons to icon tweaks and added some new features
- reworked some ui
- a couple things to better fit into 2.2091

**Fixed**

- api oops (also made it optional)
- some questionable safety in better scale
- some issue with editor position bar
- trigger indicators lol

**Removed**

- hide ui feature
- text object utils feature
- some dependencies

**Internal**

- rewrote settings
- use geode::Button/geode::Toggler in all ui
- a bunch of stuff for 2.2091
- add krita files into resources

## v0.1.0-beta.13
**Added**

- 1/4 move keybinds
- moved zoom keybinds into silly keybinds instead of zoom input

**Removed**

- mobile support (until 2.209 or next android launcher update due to a bug i quite literally can do nothing about)

## v0.1.0-beta.12
**Added**

- made better layers togglable without editor reload
- some very bare bones better edit compat stuff so no one can complain ***BETTEREDIT IS STILL UNSUPPORTED***
- tweaked the ui for better layers a bit

**Fixed**

- some editor position bar stuff
- custom obj crash with preview obj
- cleanup drawing and enable/disable for trigger indicators

## v0.1.0-beta.11
**Added**

- updated credits

**Fixed**

- memory leak with edit tab bar (i think)

## v0.1.0-beta.10
**Removed**

- optimize setting from group label shenanigans cuz it was lowk js unused and its better to always have it set to optimize

**Fixed**

- mayb a crash on android ???? either way i bumped the silly api version which was needed so wtv

**Internal**

- a tiny bit of cleanup to make code more consistent

## v0.1.0-beta.9
**Fixed**

- enabled toggles on features appearing at the end of the settings list instead of the start
- description cuz i didnt expect to actually release this in 2.2081
- zoom input not disabling properly leading to dereffing null on editor zoom :fire:

## v0.1.0-beta.8
**Added**

- bumped geode version

**Fixed**

- crash when selecting objs prolly

## v0.1.0-beta.7
**Added**

- some silly settings button textures
- editor position bar description in about
- better incompat docs for editor position and zoom input

**Fixed**

- contributing.md being a bit outdated

## v0.1.0-beta.6
**Added**

- editor position bar

**Fixed**

- some potentially unsafe shenanigans with better edit menu/move menu

## v0.1.0-beta.5
**Added**

- settings search
- incompat warnings
- moved scale/scale xy keybinds to silly keybinds
- more popup customization

**Fixed**

- context menu spacers
- crash with better layers
- dumb way of doing things with default object options
- better scale with tinker

**Internal**

- more refactoring lol (this time to the feature system, feature metadata is now a bit cleaner)

## v0.1.0-beta.4
**Added**

- better easing select
- context menu
- trigger type boxes
- complete feature list
- better edit menu
- trigger indicators
- feature list in about
- reset setting button
- group scroll secondary group modifier
- made ruler a bit nicer to use
- shift change modes fix
- changed line wrapping for setting names
- opacity setting button types

**Fixed**

- place object preview for the millionth time
- a couple easing preview graphs
- flood fill being off grid and selecting incorrectly
- group label shenanigans doing some shenanigans
- some ui stuff
- settings popup close button order
- hook prio again
- reverted text obj utils to not have multi text edit (in the process making it actually work again lol)
- a bunch of other stuff i forgot lol

## v0.1.0-beta.3
**Added**

- api for disabling features
- group scroll
- group label shenanigans
- split some features
- editor bug fixes
- overhauled settings popup
- new keybinds system
- contributing (making features guide)
- more selection utils
- license

**Fixed**

- a couple features just not working lol
- keybinds

**Internal**

- ***refactor fucking everything***
- features now use a module system similar to tinker

## v0.1.0-beta.2
**Added**

- pretty heavily reworked flood fill for desktop
- miscellaneous tab
- hide in playtest
- removed replace obj (for now, rework coming)
- setting min/max
- made better layers faster
- bumped silly api version
- better tinker compat
- better edit incompat

**Fixed**

- default object options working in general :pray:
- default object options bool settings
- default object options initializing trigger values wrong
- use json and simple default obj options not working together
- copy paste obj string not copying to clipboard unless u click the button twice
- better edit/better touch prio better scale compat
- ugly layer lock color
- free snap colors still showing if hsv overlay/color overlay was enabled
- some crashes
- hook prio

**Internal**

- some cleanup and refactoring so styling is a bit more consistent
- ported ui code to actually good ui builder for more features
- a bunch of little changes mainly cuz i merged utils into silly api

## v0.1.0-beta.1
**Added**

- floodfill
- setup startpos
- templates
- better layers
- some general options
- reworked replace object
- strenum settings
- editor reload warnings for settings
- button customization

**Fixed**

- a couple more features not disabling properly
- better obj tab icons custom tab
- i think settings description was broken soooo fixed that too ig
- some scale control stuffs (including be support)
- some ruler stuffs
- zoom input setting names so theyre a bit less confusing
- arrow navigation in setting menu
- not being able to type floats in zoom input
- copy paste obj string

**Internal**

- use my api now
- reorganize resources

## v0.1.0-alpha.10
**Added**

- zoom input
- new temp logo pt2
- some new drawn icons i may or may not adopt for the rest of the features
- a bit of settings reorganization
- dependencies

**Fixed**

- a couple features not disabling properly
- be a bit more honest in about :3

**Internal**

- some formatting tweaks

## v0.1.0-alpha.9
**Added**

- scale input and hack
- tweaked text obj utils ui

**Fixed**

- replace object filter i hope
- multiple replace object find button bugs
- replace object toggle position
- better select all keybinds
- all features with selections ignoring layers

**Internal**

- i did my promised studying and still didnt rly clean up anything but wtv
- use my settings api properly \<\/3

## v0.1.0-alpha.8
**Added**

- text object utils

**Fixed**

- android build

## v0.1.0-alpha.7
**Added**

- better select all
- github

**Fixed**

- some ui in replace obj
- selection
- realise im stupid and i should use the geode::Function typedef \<\/3

## v0.1.0-alpha.6
didnt rly have to rewrite freesnap its pretty much the same :3

**Added**

- free snap

**Fixed**

- color settings
- better object tab icons (fr)

## v0.1.0-alpha.5
ruler rewrite done !

**Added**

- settings logos/config/keybinds
- about md
- ruler

**Fixed**

- settings fr
- better object tab icons (i think)

**Internal**

- a bunch of tweaks to util stuffs

## v0.1.0-alpha.4
basically one shot the entire settings popup :fire:

**Added**

- settings popup

**Internal**

- tweaked settings a bit

## v0.1.0-alpha.3
omg this took almost 2 weeks how did i go from *silly find/replace menu* to *ive made multiple parsers which dont work and i dont know y help* \<\/3

**Added**

- replace object (which is a whole lot more than that !)

**Fixed**

- default object options generating the wrong obj string

**Internal**

- replace utils-object with a whole overcomplicated suite of editor utils (which i *might* make an api in the future)
- polish setupnode a bit

## v0.1.0-alpha.2
copy/paste clipboard

dont think hjfod/andy will mind (tbf im also ~~stealing~~ other be features for this :3)

**Added**

- copy/paste clipboard

**Internal**

- rewrote my settings impl cuz it was bad (and now its still bad js slightly less bad)

## v0.1.0-alpha.1
2 initial features done :3

i js wanted to stat a changelog early so i can see how much stuff im doing

**Added**

- default object options
- (better) object tab icons