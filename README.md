# SprungUITechTest
A responsive character selection menu prototype developed in Unreal Engine using C++ with Blueprint-assisted UI layout and presentation.


## Main Systems

### Developer Settings

A custom developer settings class is used to assign the primary character data asset used by the UI system.

This allows the project data source to be configured without hardcoded asset references.

---

### Character Registry Subsystem

`UCharacterRegistrySubsystem`

Responsible for:
- Loading character data from the configured data asset
- Caching character and class data
- Providing filtered character queries
- Serving as the central data access layer for the UI

---

### Character Selection Widget

Acts as the main UI entry point.

Responsible for:
- Initializing the screen controller
- Providing widget references and widget classes
- Managing the top-level menu layout

---

### Character Screen Controller

Responsible for:
- Managing the lifecycle of character card widgets
- Managing class button widgets
- Grid rebuilding
- Selection state
- Filtering logic
- Widget pooling
- Delegate binding
- Synchronizing UI state updates

The controller separates screen behavior from widget presentation logic.

---

### Character Card Widget

Responsible for:
- Displaying character information
- Loading portraits asynchronously
- Handling card interaction states
- Broadcasting selection events

---

### Class Button Widget

Responsible for:
- Displaying class/category information
- Handling filter button states
- Broadcasting filter selection events

---

## Data Flow

1. Developer settings specify the character data asset
2. The Character Registry Subsystem loads and caches the data
3. The Character Selection Widget creates the screen controller
4. The controller requests filtered data from the registry
5. Character cards and class buttons are created or reused from pools
6. Portraits and icons are loaded asynchronously
7. UI updates based on selection and filtering state

---