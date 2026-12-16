local active_border_color = { colors = { "rgba(89b4faff)", "rgba(a6e3a1ff)" }, angle = 45 }
local inactive_border_color = "rgba(313244cc)"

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

-- A faint blue glow around the focused window, like a taxiway lamp in the fog
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(89b4fa33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
