local active_border_color = { colors = { "rgba(b88af2ff)", "rgba(f2a03aff)" }, angle = 45 }
local inactive_border_color = "rgba(181b26cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint violet glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(b88af233)",
      color_inactive = "rgba(00000000)",
    },
  },
})
