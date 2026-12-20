# Overlay `x03`

Area overlay. Its 12 local source files under `src/overlays/x03/` own their switch tables. The first local routine, `func_801162C4`, was previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x03`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_8011DF10` | Scale, rotate and mirror the parts of a sprite before submitting visible quads. Proposed name: `x03_DrawSpriteParts`. |
| `func_8012434C` | Play a triggered animation and read idle bounds from the first frame of the subtype. |
| `func_8011E984` | Link the contacted object and save its facing if the subtype is nonzero. |
| `func_8011EC1C` | Skip subtype 4 and mark the second object before reacting to contact. |
| `func_8011F490` | Link the second object for contact result 2 when its variant is nonzero. |
| `func_80131194` | Stop the player at X 440, start both actors and wait for their arrival. |
| `func_80133724` | Spawn type-0x32 actors and adjust the subtype of unflagged entries in area 1. |
| `func_8012567C` | Alternate timed movement and turns, advancing when the player enters range. |
| `func_80127B48` | Start a spinning object and accelerate it downward as it moves. |
| `func_8011BB4C` | Move the player to the receiving swing and resume swinging after the catch. |
| `func_8012C330` | Sequence three effects, grant item 20 if absent, then release the player and move left. |
| `func_80121320` | Alternate timed steps forward and backward while in range, then charge. |
| `func_80123708` | Track the falling object through two bounces and start event 31. |
| `func_801206E8` | Jump back, spin on the rebound and pause before moving again. |
| `func_801226DC` | Limit rebound speed and restore the active state after a delay. |
| `func_80122104` | Fall to the ground and coordinate a timed impact sequence with the player. |
| `func_8011FD48` | Rotate while falling, bounce twice and resume the saved action. |
| `func_801219F0` | Walk, choose actions by camera distance and turn at obstacles. |
| `func_80120DD8` | Accelerate past the camera, slow down and reverse after two timed animations. |
| `func_80123EC8` | Dispatch movement and hit reactions, then release the object and update its parent counter. |
| `func_80125048` | Alternate walking and waiting, turning at obstacles or toward the player. |
| `func_80125EB8` | Hold a variant animation for a random interval, then play its exit. |
| `func_80126068` | Rise until the upper probe hits and align to the ceiling. |
| `func_80126174` | Move down until the lower probe touches ground, then adopt the ground angle. |
| `func_80126288` | Advance to a wall or the player, then descend and turn to the ground slope. |
| `func_8012659C` | Move to the right wall and descend until offscreen. |
| `func_801267DC` | Jump, slide on landing or spin downward before resuming movement. |
| `func_80127098` | Advance the timed animation sequence and update the player's action. |
| `func_801273B0` | Launch a spinning sprite, then accelerate it downward. |
| `func_8011D098` | Move in depth, trigger the selected event and restore the original depth. |
| `func_8011D6A8` | Launch and rotate the object, then check for contact after a delay. |
| `func_8011DA00` | Launch sideways, rotate for twenty ticks and reverse on landing. |
| `func_80123510` | Wait for sustained camera proximity after landing before switching modes. |
| `func_801203F8` | Jump, optionally create a landing effect, then resume the saved state. |
| `func_80121F94` | Spin in the facing direction and accelerate downward to a speed limit. |
| `func_80122FB0` | Use ground contact and camera proximity to advance a timed animation sequence. |
| `func_801231F8` | Animate a jump with optional depth adjustment and a delayed mode change. |
| `func_80124700` | Change animations during a jump and restore the original height. |
| `func_801245BC` | Reverse the rotation direction as the sprite rocks back and forth. |
| `func_8012487C` | Rock in place and jump when the player enters range. |
| `func_80124A44` | Check for walls and missing ground 24 units ahead. |
| `func_80124B84` | Set the sprite up and adjust its tilt as it drops into view. |
| `func_80124CFC` | Delay the sprite entry or play a short animation while following ground tilt. |
| `func_8011EF08` | Choose a contact code by subtype within the reach of the other object. |
| `func_8011F2B4` | Select the hit reaction by variant and reverse facing on launch. |
| `func_8011F8F4` | Advance the frame and apply its signed horizontal step and vertical offset. |
| `func_8011FA40` | Limit ground tilt to eight units and save the contact index. |
| `func_80118148` | Choose the sprite path, starting height and depth. Proposed name: `x03_PathSelect`. |
| `func_80118514` | Drift quickly across the view and restart from the left edge. |
| `func_80118720` | Drift more slowly and choose the starting height by area. |
| `func_8011828C` | Move along the chosen path and restart the sprite out of view. Proposed name: `x03_PathMove`. |
| `func_80118A48` | Set the palette and depth, then select a drift pattern. |
| `func_80118C7C` | Animate a sprite or pulse its scale and height on separate timers. |
| `func_80119A14` | Signal the nearby player state and slide left and back. |
| `func_80119BC4` | Coordinate paired objects and pause the player during timed events. |
| `func_8011A124` | Rock on contact, then spin and drop out of view after four cycles. |
| `func_80119038` | Set rotation tables and offsets for each link and bounds at the end. |
| `func_80119158` | Rotate a link about its parent and oscillate the end link. |
| `func_80119894` | Dispatch chain setup and motion by area, then release the object. |
| `func_801192E0` | Select motion from contacts at the end of the chain, then rotate from the root. |
| `func_8011A674` | Pull the player toward the object with increasing speed until within 16 units. |
| `func_8011A7B0` | Check the player state, depth, approach angle and distance. |
| `func_8011A8D8` | Turn toward the selected angle in steps of at most two. |
| `func_8011AA44` | Oscillate while waiting for the player to come within range. |
| `func_8011ABC0` | Track the player and start the pull on contact. |
| `func_8011AD84` | Pull the player in, then move forward and reverse to the saved position. |
| `func_80130900` | Spawn at most two children in the player range selected by subtype. |
| `func_80131564` | Alternate dialogue between actors and move them offscreen in turn. |
| `func_8012EFFC` | Advance a conversation according to progress and the item trigger. |
| `func_8012FB00` | Initialize one of two sprites and dispatch the contact event by progress. |
| `func_8012FCE0` | Apply horizontal drift above a height limit or vertical gusts in three ranges. |
| `func_8013018C` | Spawn area actors, linking children to the first and third entries. |
| `func_8013058C` | Spawn along either player path and alternate sides on the higher path. |
| `func_80130C34` | Select the area event list and register spawned actors. |
| `func_8013133C` | Pause the player, run the third actor's timed dialogue and release both. |
| `func_80131CB0` | Wait for a cue and jump the player toward the actor. |
| `func_801320D0` | Run the first actor's conversation and skip the reward on repeat visits. |
| `func_8013261C` | Initialize, dispatch and release the area event. |
| `func_80133A18` | Trigger dialogue in the player range and bounce until out of view. |
| `func_8012754C` | Dispatch patrol and impact states, then remove the object or delay its respawn. |
| `func_8011B018` | Swing around the center angle and count the remaining half swings. |
| `func_8011B3A0` | Wind up and launch the player in the chosen direction. |
| `func_8011B728` | Move the player to the paired object or a fixed destination. |
| `func_8011BDC0` | Dispatch the swing states and adjust the sprite angle. |
| `func_8011BFDC` | Resume swinging after the receiving object catches the player. |
| `func_8011C174` | Initialize a swing and its child, then dispatch by variant. |
| `func_8011C3CC` | Select a child frame and rock the parent about its starting position. |
| `func_8011C8EC` | Hold the player on contact, grow the object and start the stage transition. |
| `func_8011CB9C` | Initialize the transition objects and update the parent or a scaled child. |
| `func_8012D124` | Patrol within horizontal limits, turn on contact and alternate action choices. Proposed name: `x03_Patrol`. |
| `func_8012D6C8` | Turn toward the player and accelerate diagonally until blocked or timed out. |
| `func_8012DA00` | Rotate toward a random heading and back while spawning two types of children. |
| `func_8012DE7C` | Follow a jump arc, rise after landing and hover before resuming. |
| `func_8012E28C` | Reverse vertical movement and follow the player's facing while hovering. |
| `func_8012E874` | Dispatch the patrol variants and restore the original position after a delay. |
| `func_80117134` | Select visible model columns and update area-specific graphics. |
| `func_801162C4` | Interpolate the vertical limit along each area's horizontal profile. Proposed name: `x03_HeightProfile`. |
| `func_801167E4` | Run area callbacks and manage exits and player transitions. Proposed name: `x03_AreaUpdate`. |
| `func_8012B35C` | Choose dialogue for trigger 41 and run its movement and player release sequence. |
| `func_8012BCCC` | Move the player with the falling actor and pause after landing. |
| `func_8012BF60` | Face the player on contact and wait for message 5 to finish. |
| `func_8012C110` | Advance on event state 3 or show message 6 and release the player. |
| `func_80129EAC` | Face the player, choose dialogue and run the jump sequence for event 0x7D. |
| `func_8012A9BC` | Select a dialogue route, move the jumping trigger and release the player. |
| `func_8012B0AC` | Initialize trigger bounds and animation and retire completed triggers. |
| `func_80129010` | Move the player onto the actor and run the timed departure sequence. |
| `func_8012C5D0` | Initialize the actor and dispatch the current event phase. |
| `func_8012C868` | Test vertical probes and horizontal movement limits. |
| `func_8012CA90` | Choose a random delay near the camera and set the subtype bounds. |
| `func_8012CDB8` | Patrol with vertical oscillation, spawn an effect and reset the bounds. |
| `func_8012E584` | Start the falling animation and change the player mode on the second step. |
| `func_8012E700` | Choose the subtype animation, accelerate vertically and spin according to facing. |
| `func_8012ECF0` | Move a sprite relative to its parent using angular offsets and a subtype speed. |
| `func_80128590` | Move left and down to a fixed point, then wait twice before setting the event flag. |
| `func_80128780` | Move up with the player held 16 units above the actor. |
| `func_8012897C` | Show message 15 on interaction and restore the player when it finishes. |
| `func_80128BB8` | Dispatch the five actor variants and restrict player movement for variant 4. |
| `func_80128D7C` | Set subtype bounds, model and animation and apply the area 2 override. |
| `func_801175D4` | Advance seven independent palette sequences every eight ticks. Proposed name: `x03_CyclePalettes`. |
| `func_801178B8` | Animate six digits and the trailing display element, then release the slot. Proposed name: `x03_ScorePopupUpdate`. |
| `func_80117C4C` | Set up visible score digits in a free display slot. Proposed name: `x03_ScorePopupInit`. |
| `func_80129BE0` | Start the progress event and prepare the transition to stage 10. |
| `func_8011D4F4` | Run animation 0x42 for two timed phases, then restore rotation from the table. |
| `func_8011F788` | Advance the frame or follow a frame pointer, reload collision bounds, and report flagged transitions. |
| `func_80122E70` | Load the variant animation and apply vertical motion until ground contact. |
| `func_8012CFFC` | Oscillate vertically during a timed animation and switch back to the first animation. |
| `func_8011A408` | React to contact with a diminishing swing, then reset the rotation. |
| `func_8011A5C0` | Set bounds and clear the contact flag after the swing update. |
| `func_8011C648` | Test for player overlap on all three axes while interaction is enabled. |
| `func_80132B04` | Apply or clear event 0xAA and restore the player state after a 200-tick countdown. |
| `func_80132C88` | Check the trigger position or update event 0xAA. |
| `func_80132D7C` | Advance the event task while enabled and release it when finished. |
| `func_80133004` | Check progress or update the 300-tick countdown for event 0xAB. |
| `func_80133FD4` | Start or update the active substate according to progress. |
| `func_8011A318` | Set bounds from the subtype table and clear the hit flag after each update. |
| `func_8011EB3C` | Select the second object's hit state and facing on contact. |
| `func_8012A7A4` | Activate on contact or event 0x7D and animate the sprite. |
| `func_8012B22C` | Initialize the trigger, dispatch its active update and release it. |
| `func_8012F400` | Set bounds, palette and animation before running the sprite update. |
| `func_8011CF9C` | Select the object’s starting state from the current area and progress. |
| `func_8011F070` | Set the timed reaction and its motion after a qualifying contact. |
| `func_80128148` | Animate the object as it descends and rebounds on contact. |
| `func_801282F0` | Animate the rebound variant with a faster horizontal drift. |
| `func_80127D6C` | Move the sprite into position and advance the paired-object event on contact. |
| `func_80127F58` | Animate and move the second sprite into position for the paired-object event. |
| `func_80129A28` | Initialize bounds and select the animation from the progress flag. |
| `func_8012B9DC` | Initialize bounds, select an animation, and set the x coordinate when progress is complete. |
| `func_80118044` | Select the sprite animation by subtype and progress, then update or release it. |
| `func_8011F218` | Run the hit reaction and set the second object’s facing on contact. |
| `func_80132A58` | Advance the event when the player reaches the trigger position. Proposed name: `x03_PlayerTrigger`. |
| `func_80124514` | Set the sprite’s bounds and texture before updating its animation. |
| `func_80117114` | Run the object update. |
| `func_8011CF94` | Return immediately. |
| `func_8011E660` | Run the object-pair handler. |
| `func_8011E7C4` | Record the contact offset and mark the linked object. |
| `func_8011EFD4` | Start the hit reaction when neither the object nor scratch state blocks it. |
| `func_8011E748` | Run the object-pair handler. |
| `func_8011F158` | Run the object-pair handler when the second object has no child. |
| `func_8011F720` | Clear the scratch counter on a successful object-pair check. |
| `func_8011F754` | Clear the scratch counter on a successful object-pair check. |
| `func_80132610` | Set the object state to 3. |
| `func_801329A4` | Return immediately. |
| `func_801329AC` | Set the object state to 3. |
| `func_80132A50` | Return immediately. |
| `func_80132D70` | Set the object state to 3. |
| `func_80132EE4` | Return immediately. |
| `func_80132EEC` | Advance the substates when both progress conditions hold. |
| `func_80133138` | Set the object state to 3. |
| `func_801333BC` | Return immediately. |
| `func_801333C4` | Set the object state to 3. |
| `func_8013396C` | Return immediately. |
| `func_80133974` | Set the object state to 3. |
| `func_8011F6DC` | Clear the scratch counter on a successful check when the second object has no child. |
| `func_8011F634` | Run the hit reaction when the object-pair check succeeds. |
| `func_80128B68` | Animate or run the active substate. |
| `func_80127D18` | Select the animation and starting frame for the object subtype. |
| `func_8011E680` | Run the hit reaction, clear the scratch counter, and copy the facing flag. |
| `func_8011E768` | Run the hit reaction, clear the scratch counter, and copy the facing flag. |
| `func_8011F67C` | Select the object-pair handler by type when the second object has no child. |
| `func_8011EDBC` | Activate the second object on overlap and choose its next state from the progress flag. |
| `func_8011E6DC` | Record the collision offset and the second object on contact. |
| `func_801329B8` | Initialize, advance, or release the object according to its state. |
| `func_801333D0` | Initialize, advance, or release the object according to its state. |
| `func_8013368C` | Initialize, advance, or release the object according to its state. |
| `func_80133980` | Initialize, advance, or release the object according to its state. |
| `func_8012A92C` | Advance on contact or initialize the active substate when progress is complete. |
| `func_80128498` | Select the update for the current substate. |
| `func_80128514` | Select the update for the current substate. |
| `func_80128900` | Select the update for the current substate. |
| `func_8011D620` | Run the reaction once for each of a successful check and a positive timer. |
| `func_8011F188` | Record a contact and set the linked object’s facing and trigger. |
| `func_80118F9C` | Reset motion and record the object’s position relative to its parent. |
| `func_8012A634` | Initialize bounds and select the starting animation frame. |
| `func_80134048` | Initialize collision bounds, model and animation from the subtype table. |
| `func_8011EE24` | Mark the second object and spawn an effect when their collision boxes overlap. |
| `func_80118B88` | Set up and update the sprite while its event flag allows it. |
| `func_8012EF14` | Initialize the sprite, advance its animation, or release it. |
| `func_8011845C` | Initialize the subtype animation, update the sprite, or release it. |
| `func_8012C9BC` | Test facing and probe ahead at the current height and four units above. |
| `func_8011DE38` | Start the action, advance after a countdown, and rotate according to facing. |
| `func_80132F2C` | Run the event countdown and clear its flags when the task ends. |
| `func_8011FC48` | Pick a random entry from a table based on distance from the camera. Proposed name: `x03_RandomByCameraDist`. |
| `func_8011E858` | Start the contact reaction when the objects overlap and contact is enabled. |
| `func_8012CC64` | Run the timed animation and select the next delay. |
| `func_8011C75C` | Run a timed transition and activate two linked objects. |
| `func_8012F510`, `func_8012F808` | Run event 13 on contact and restore the player if the completion flag was already set. |
| `func_8012F69C`, `func_8012F994` | Run event 14 on contact and restore the player when it ends. |
| `func_80132798` | Spawn type 0x1A and 0x32 objects when the progress flags permit. |
| `func_801331E4` | Spawn type 0x32 objects and attach unflagged entries to the parent. |
| `func_80133468` | Spawn a second type 0x32 list unless the progress byte equals 255. |
| `func_8011FB5C` | Check the facing flag and probe at a rotated 16-unit offset. |
| `func_80128F34` | Update the actor and wait for variant 3 to finish animating before release. |
| `func_8012A98C` | Test that `D_8009C430` is set and `D_8009C1C5` is below 255. |
| `func_8012B008` | Update the two trigger substates for index 40. |
| `func_8012BBA8` | Handle the trigger for index 41 and advance active animations. |
| `func_8013254C` | Select the event handler by area and substate. |
| `func_80133144` | Run the task update while the event flag is set, or finish and release it. |
| `func_801341B0` | Start the active substate when both progress flags permit, or finish and release the actor. |

All other functions in this file are still `INCLUDE_ASM`.

## Object lists

The three list readers stop at a flags value of 255. Bit 7 selects the
allocation pool. With bit 7 clear the object also receives the extended
record fields and a pointer to the parent.

In `func_80133468` the per-entry selector is the result of comparing
the slot with 40. The next check compares that result with 40, so it
cannot skip a record. The initial check of `D_8009C130` still gates the
whole list.

`func_80133724` also compares the boolean slot test with 40 and 41, so
neither check can skip an entry. In area 1 it increments the subtype
of each unflagged entry.

## Paired movement

`func_80128498` and `func_80128514` call `func_80127D6C` and
`func_80127F58`, respectively, while `unk5` is zero. The movement
routines start animation 1 and wait for `D_8009C257` to become nonzero.
The second sprite continues to animate during this wait.

Once moving, both sprites use the same initial velocities but clamp
their integer X to different minimums. The first stops at 500 and
the second at 536. Each movement update probes at the clamped X
and integer Y plus 16. A nonzero probe result advances the shared
progress byte and enters substate 3 only when the sprite has reached
its X limit. The first sprite also clears its facing field. Both wait for the shared byte to equal 4 before setting
`unk5 = 1` and clearing `unk6`.

## Timed sprite animation

`func_8012CC64` waits in substate 0 until decrementing
`unk20` produces −1. It then sets `unk0` to 3, reloads
`unk20` to 120, and starts the animation at `D_80139ABC`.

In substate 1 the routine advances the phase byte `unkA7` by
two and adds the signed table-derived delta to the fixed-point
Y coordinate. It advances the animation before decrementing the
timer. When the timer reaches −1, it sets `unk0` to 1, clears
`unk6`, advances `unk5`, and picks the next delay from
`D_80135190` using the low four bits of the random value. It sets
`unkB4` to 1 for a nonzero delay or 0 otherwise, then restarts
the animation at `D_80139ABC`.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x03`.

| Enclosing routine | Internal split |
|---|---|
| `func_8011A408` | `func_8011A4B4` |
| `func_8011AA44` | `func_8011AAF4` |
| `func_8011C648` | `func_8011C678` |
| `func_8011CB9C` | `func_8011CE24` |
| `func_801203F8` | `func_801205D8` |
| `func_801219F0` | `func_80121F54` |
| `func_80122104` | `func_80122258` |
