
# Blueprint Primary Asset Async Preload

Plugin exposing primary asset preloading to blueprints. Unlike regular AsyncLoad functions preload does not prevent the loaded assets from being unloaded from the memory. As such, it does not require calling Unload functions. Simply store the loaded assets as UPROPERTY and they will stay in memory. Garbage collection will unload them automatically when they are no longer used.
</br>The plugin's preload functions have extended bundle loading support, which will return the loaded primary asset and the loaded bundle assets separately, making it much more suitable for runtime asset loading than regular load functions.

## Usage

The plugin's functions work similarly to regular AsyncLoad functions. Specify the primary asset, and the Completed event will fire once it's loaded. The functions will return the loaded primary asset, which can be stored to keep it from being GC'ed.
</br>Optionally bundles can be specified, which will be loaded alongside the primary asset and returned as separate pin.
</br>You can store both the loaded primary asset and loaded bundle assets or any of them, depending on use case.

<img width="705" height="439" alt="obraz" src="https://github.com/user-attachments/assets/cef90039-ba99-4087-b754-0b5ba005c968" />

## Example

Example of my data asset that stores directional anims as soft object refs (4 way or 8 way) for character dash ability. It has two bundles for each direction type (Cardinal or Ordinal). In this case I load only Cardinal (4 way) anims and store them in the LoadedAnims property to keep them loaded in for as long as the character exists.
</br>Note that the primary asset itself is stored as a hard ref, so I'm effectively loading the bundle animations only.

<img width="872" height="285" alt="obraz" src="https://github.com/user-attachments/assets/045faa30-f7f2-4f74-a362-b95996342baa" />

## License

[MIT](https://choosealicense.com/licenses/mit/)
