# things i need to do before full release
- make modifertype setting buttons their own thing that let u pick multiple modifiers
- finish trigger ui feature
- make a startpos disabled extra in group label shenanigans
- make paste button clickable with copy obj strings if u have an obj string in ur clipboard
- add option to copy obj strings to interpret a single integer string as object id thats placed in center
- add compat feature in core that lets you open ui scale/better trail settings
- a btn to copy particle string to clipboard
- make sure everything disables in the best way possible
- double click to edit object (shift to edit group)
- duration and rate sliders/inputs in easing preview
- file path settings button
- make group label shenanigans atleast support p1/p2/c for advanced follow
- add the custom filters system in whatever way i eventually decide
- create gradient with selection button (or if nothings selected create a square of objects)
- multiline text thingy with like justify and stuff
- make keybind stuff use my new sillyapi settingcache system

# things i can do whenever
- hide stuff in editor ui
- popup to show all z layers (or editor layers) in selection and let you change them individually (refer to shadys dms)
- translations mayb ??????? (no)
- clean up better select all code (this also means renaming the arrow textures to their actual names and not js numbers)
- reorganize mod.json keybinds to reflect feature order
- refactor whatever the fuck is going on in ruler
- make easing buttons inheret from geode button set their id inside easing popup not in init
- mayb some uniform system for select filters throughout the mod cuz a few features use that alrdy
- optimize better edit menu createbuttons by only calling it once in init (just block it until lel valid then call onenter)
- mayb actually subnamespace shared idk
- mayb a better system for "if key down" other than a listener + fields
- font builder with custom objects (prolly not)
- instead of converting from string to modifier in .down, do that in another helper method in setting-base.hpp

# porting to 2.209
- in my hacks to make keybinds popup work, i should change cclabelbmfont to geode label cuz it will be changed in geode ui byy then
- finish icon tweaks
- add view tab buttons for trigger indicators
- add some recommended dependencies (my editorwindowpopup mod, idk wat else but i wanna add a couple more)
- rename object tab icons to icon tweaks and change the ugly view tab icons and the ui eye with the be ui eye and mayb some other stuff
- tinker ui scale listener
- add good grid as an api so i can make the grid limits support the hacky no constraints setting
- disable alt drag setting (intiializesnapobject event)