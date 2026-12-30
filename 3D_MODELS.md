# 3D models

[Back to the owl](README.md) · [How to print](GUIDE.md#2-print) · [Put it together](GUIDE.md#6-put-it-together)

**Click a name or a picture.** GitHub opens the model and you can turn it. The download button is on the same page.

> **Test version, December 2026.** The fits were tried on printed test pieces, and the first complete owl was printed on 29 December 2026. Not confirmed yet: the four lines on the back panel, the ledge of the eye covers on all sides, the stops for the bridge, the holes for the buttons, the open tail, the bridge glued in with a wired plug. Light and heat are not measured. [The full list](GUIDE.md#what-is-tested)

> **Body and back panel must be from the same version.** Since 29 December 2026 the hooks of the panel sit in another place. An older panel does not close on this body, and this panel does not close on an older body. If you have an older body, keep the older panel, or print both again. [The older files are here](https://github.com/QuestionableDevices/filin/tree/04c0fa6/print).

## The whole owl
| [<img src="pictures/part_whole.jpg" width="400" alt="The whole owl">](3d/whole_owl.stl) | [<img src="pictures/owl_in_parts.jpg" width="400" alt="The owl pulled apart">](3d/owl_in_parts.stl) |
|---|---|
| **[Turn the owl](3d/whole_owl.stl)** | **[See how the parts fit](3d/owl_in_parts.stl)** |

These two are only for looking. Print the files below.

## Files to print
| | |
|---|---|
| [<img src="pictures/part_bridge.jpg" width="240" alt="Bridge">](print/5_contact_bridge.stl) | **[Bridge](print/5_contact_bridge.stl)**<br>Holds the socket inside the body<br>Size on the bed: 47 x 27 x 8 mm<br>Supports: off<br>Plastic: 2 g |
| [<img src="pictures/part_panel.jpg" width="240" alt="Back panel">](print/1a_back_panel.stl) | **[Back panel](print/1a_back_panel.stl)**<br>Holds the board. The text on its back says how to connect the owl. One color, any color<br>Must be from the same version as the body<br>Size on the bed: 64 x 159 x 10 mm<br>Supports: off<br>Plastic: about 40 g together with the tail and its supports |
| [<img src="pictures/part_tail.jpg" width="240" alt="Tail">](print/1b_tail.stl) | **[Tail](print/1b_tail.stl)**<br>The tail feathers. Hollow behind, so the light can pass<br>Size on the bed: 71 x 111 x 10 mm<br>Supports: on, tree<br>Plastic: see the back panel |
| [<img src="pictures/part_body.jpg" width="240" alt="Body">](print/2_body.stl) | **[Body](print/2_body.stl)**<br>Holds the lights. The openings on its sides draw the wings<br>Size on the bed: 101 x 187 x 92 mm<br>Supports: on, tree<br>Plastic: about 160 to 167 g with supports, depends on the slicer. About 9 hours<br>Must be from the same version as the back panel |
| [<img src="pictures/part_legs.jpg" width="240" alt="Legs">](print/3_legs.stl) | **[Legs](print/3_legs.stl)**<br>Both legs in one file<br>Size on the bed: 164 x 58 x 76 mm<br>Supports: on, tree<br>Plastic: 29 g with supports |
| [<img src="pictures/part_eyes.jpg" width="240" alt="Eye covers">](print/4_eye_covers.stl) | **[Eye covers](print/4_eye_covers.stl)**<br>White, 0.6 mm thick. One pair<br>Size on the bed: 34 x 12 x 0.6 mm<br>Supports: off<br>Plastic: 1 g |

**Print the bridge first.** It is small, and it shows if your socket fits. If you know that it fits, print it on one bed with the back panel.

- For all parts: 0.4 mm nozzle, 0.2 mm layers, 3 walls, 15 % infill.
- The files already lie the right way. Do not turn them.
- All settings: [guide, Print](GUIDE.md#2-print)

## Files to edit
STEP files for Fusion, FreeCAD, Onshape and others. Same size and position as the print files, in millimetres. You can cut, add, and move faces. There are no sketches and no history, because the owl was made by scripts. The body has about 3,000 small flat faces, so rounding its edges often fails. `whole_owl.step` has all parts in their place. After a change, export the part as STL and print it as before.

- [Bridge](cad/5_contact_bridge.step)
- [Back panel](cad/1a_back_panel.step)
- [Tail](cad/1b_tail.step)
- [Body](cad/2_body.step)
- [Legs](cad/3_legs.step)
- [Eye covers](cad/4_eye_covers.step)
- [The whole owl](cad/whole_owl.step), 39 MB

Keep these places as they are, or the parts will not fit: LED seats, eye holes, screw posts, tail slot, leg pegs, box header window. The side openings draw the wings: changing them changes the light.

The license below is also for these files. If you share a changed part, name Kre0L.

## License
[CC BY-SA 4.0](LICENSE-3D) for all 3D files here, to print and to edit. Print, change, share and sell it. Name Kre0L, and share changed versions under the same license.
