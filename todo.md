# things i need to do before full release
- make modifertype setting buttons their own thing that let u pick multiple modifiers
- finish trigger ui feature
- make a startpos disabled extra in group label shenanigans
- make paste button clickable with copy obj strings if u have an obj string in ur clipboard
- add option to copy obj strings to interpret a single integer string as object id thats placed in center
- add compat feature in core that lets you open ui scale/better trail settings
- a btn to copy particle string to clipboard
- make sure everything disables in the best way possible
- duration and rate sliders/inputs in easing preview
- file path settings button
- make group label shenanigans atleast support p1/p2/c for advanced follow
- add the custom filters feature in whatever way i eventually decide
- create gradient with selection button (or if nothings selected create a square of objects)
- mayb add warning to vanilla settings popup or hell prolly js disable it all together theres prolly an event i can listen to or smth
- make keybind stuff use my new sillyapi settingcache system
- add view tab buttons for trigger indicators
- instead of whatever ui bullshit i do in for settings popup search be more like robtop and have the arrows on both sides of the 0/0 label
- rework better select all ui
- in default object options and better layers instead of string parsing bullshit just save the arrays in json cuz u can do that no shit are you fucking stupid ?????
- option to center move controls in better edit menu and also option to split them in half across the left and right side

# things i can do whenever
- comma separated lists for group/mayb color filters (button in the popup to switch or/and)
- mayb make hide stuff position zoom/link controls sanely and also let u change the order of editor buttons
- better event listener system wtv that entails
- add icons to context menu
- popup to show all z layers (or editor layers) in selection and let you change them individually (refer to shadys dms)
- clean up better select all code (this also means renaming the arrow textures to their actual names and not js numbers)
- refactor whatever the fuck is going on in ruler
- make easing buttons inheret from geode button set their id inside easing popup not in init
- mayb some uniform system for select filters throughout the mod cuz a few features use that alrdy
- mayb actually subnamespace shared idk
- mayb a better system for "if key down" other than a listener + fields
- font builder with custom objects (prolly not)
- instead of converting from string to modifier in .down, do that in another helper method in setting-base.hpp

- fix icon tweaks
- fix feature icons not feature icon-ing on windows