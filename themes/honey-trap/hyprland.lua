local active_border_color = { colors = { "rgba(ee4a3aff)", "rgba(a8d044ff)" }, angle = 45 }
local inactive_border_color = "rgba(1a1e16cc)"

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

-- A faint red glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(ee4a3a33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
