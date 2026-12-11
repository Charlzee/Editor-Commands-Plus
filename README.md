# Editor Commands Plus
A simple mod that adds extra buttons to the editor command menu.

Please report issues on [Github](https://github.com/Charlzee/Editor-Commands-Plus/issues/new/choose)!!\
You can also suggest new features there! *(pls do I have already ran out of ideas)*

##### Im pretty new to C++ and modding so expect there to be bugs :3

# New Commands

## Create Outline
Creates an outline using invisible keyframes. Useful for organising triggers.

### Settings
| **Name**     | **Description** |
| :----------: | :-------------: |
| Editor Layer | The layer to put the outline on (-1 = Current layer) |
| Snap to Grid | Snap to the grid or not |


## Create New UI
Creates a Camera Guide and a UI trigger for you.

### Settings
| **Name**     | **Description** |
| :----------: | :-------------: |
| Editor Layer | The layer to put the triggers on (-1 = Current layer) |
| Name Groups  | Whether to name the group ids for the camera center and ui objects. (Windows/Android only) |

## Auto Create Event Triggers
Creates Event triggers with named groups for each player event (`Jump Push`, `Jump Release`, `Right Push`, `Right Release`, `Left Push`, `Left Release`)

### Settings
| **Name**           | **Description** |
| :----------------: | :-------------: |
| Editor Layer       | The layer to put the triggers on (-1 = Current layer) |
| Seperate P1 and P2 | Whether to create two separate sets of Event Triggers for player 1 and player 2 |
| Name Groups        | Whether to name the group ids for the event triggers. (Windows/Android only) |
