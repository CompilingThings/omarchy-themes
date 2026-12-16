local active_border_color = { colors = { "rgba(f38d70ff)", "rgba(f9cc6cff)" }, angle = 45 }
local inactive_border_color = "rgba(3d2f2acc)"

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

-- A faint coral glow around the focused window, like a warm valve
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(f38d7033)",
      color_inactive = "rgba(00000000)",
    },
  },
})
